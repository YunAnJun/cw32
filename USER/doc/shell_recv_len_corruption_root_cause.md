# Shell recv.len=101 / 邮箱 len 被破坏 — 根因推测

## Map 中 mailbox 的存放位置与相邻变量（可能影响它的变量）

基于 `build/cw32f030_demo.map` 的 .bss 布局（地址从低到高）：

| 地址        | 符号 / 段     | 大小   | 来源 |
|-------------|---------------|--------|------|
| 0x200001a4  | **uart_rx_ring** | 0x100 (256) | shell_uart_task.c |
| 0x200002a4  | **uart_rx_lwrb** | 0x18 (24)   | shell_uart_task.c |
| 0x200002bc  | **uart_rx_sem**  | 8          | shell_uart_task.c |
| 0x200002c4  | **shell_mailbox** | 0xc (12)  | shell_uart_task.c（yos_mailbox_t） |
| 0x200002d0  | **shell_mailbox_buf** | 0x51 (81) | shell_uart_task.c（len + data[80]） |
| 0x20000321  | *fill*        | 3          | 对齐 |
| 0x20000324  | **_default_sh** | 0x53 (83) | nr_micro_shell_core.c（cursor_pos, rcv_len, line[80], state） |
| 0x20000378  | uwTick, __sf, … | …       | 库 / 其它 |
| 0x200004c8  | _ebss / _end  | —          | 堆栈保留区起点 |

要点：

- **shell_mailbox_buf[0]（len 字节）** 在 **0x200002d0**；紧挨在它**前面**的只有 **shell_mailbox**（0x200002c4～0x200002cf），中间无空隙。  
  因此：若有人对 **shell_mailbox** 多写 1 字节（写满 13 字节），会直接写进 **shell_mailbox_buf[0]**。
- **shell_mailbox_buf** 后面是 3 字节 fill，再是 **_default_sh**。  
  **shell 的 line[80] 越界写**会落在 _default_sh 内部（state 等）或 fill，**不会直接落在 shell_mailbox_buf**。
- **uart_rx_ring** 若越界（写超过 256 字节）：会依次破坏 **uart_rx_lwrb → uart_rx_sem → shell_mailbox → shell_mailbox_buf**，是**一条能直接踩到 mailbox 的链**。
- **栈**在高端（约 0x200006c8～0x20000ec8），向下增长。栈溢出会先写堆、再写 .bss 末端（__sf、_default_sh 等），若溢出足够多，最终会写到 **shell_mailbox_buf**。

**可能影响 mailbox 的变量小结：**

| 变量 / 来源        | 如何影响到 shell_mailbox_buf |
|--------------------|-----------------------------|
| **shell_mailbox**  | 多写 1 字节即写中 shell_mailbox_buf[0]（紧邻在前） |
| **uart_rx_ring**  | 写超 256 字节会一路破坏 lwrb → sem → mailbox → mailbox_buf |
| **uart_rx_lwrb**  | 写超 24 字节会破坏 sem → mailbox → mailbox_buf |
| **uart_rx_sem**   | 写超 8 字节会破坏 mailbox → mailbox_buf |
| **栈溢出**        | 从高地址向下写，可写穿堆和 .bss 末端，最终踩到 mailbox_buf |
| _default_sh.line[] | 与 mailbox_buf 不相邻（中间有 fill），line[80] 越界不会直接写中 mailbox_buf |

---

## 现象

- `shell: recv len=101`，而协议上 uart_rx 端已把 `msg.len` 限制为 ≤ 80（`NR_SHELL_MAX_LINE_SZ`）。
- 101 = 0x65 = ASCII **'e'**。
- 伴随 “line too long!” 刷屏、终端乱码（如 `v: [D[P$s 0 C4...`）。

说明：**邮箱消息的第一个字节（len）被写成了 101**，且极可能来自某处写入了字符 `'e'`。

---

## 根因推测（按可能性排序）

### 1. 栈溢出，向下踩到 .bss，写坏 `shell_mailbox_buf[0]`（最可能）

**依据：**

- 所有 PT 任务共用一个 MSP 栈（原 1KB，现 2KB），栈在 RAM 高地址向下增长。
- `shell_task` 栈上有 `recv`（81 字节），且会循环调用 `shell(c)` → `shell_printf` / `normal_key_func` 等，栈上还有：
  - `shell_printf` 里的 `buffer[80]`、`vsnprintf` 的栈帧；
  - `normal_key_func` 等里的局部变量；
  - 若开启 `SHELL_UART_DEBUG`，还有 `ULOG_DEBUG`/printf 的栈消耗。
- 栈溢出时从栈底向下写，先写预留栈区，再写堆区，再写 .bss 末端。若溢出足够多，会写到 `shell_mailbox_buf`。
- 写下去的内容是“当时栈上的数据”。若某次调用里栈上存在字符串或格式化结果（例如 “line too long!” 里的 `'e'`，或其它含 0x65 的数据），就可能恰好把 **0x65** 写到 `shell_mailbox_buf[0]`，从而出现 **recv.len = 101**。

**结论：**  
栈紧张 + 多次 `shell()`/printf 调用导致栈溢出，溢出内容中某字节为 `'e'`(0x65)，写到了邮箱缓冲区的第一个字节。

---

### 2. nr_micro_shell 的 `line[]` 越界写，在特定链接顺序下踩到邮箱（需链接顺序配合）

**依据：**

- `struct nr_micro_shell` 里有 `line[NR_SHELL_MAX_LINE_SZ]`（80 字节），合法下标 0..79。
- `normal_key_func` 里：
  - `sh->rcv_len++` 然后 `sh->line[sh->rcv_len] = '\0'`；
  - 当 `rcv_len` 从 78 到 79 时，会写 `line[79]`（合法）；
  - 若某路径让 `rcv_len` 到 79 再加一次，就会写 **line[80]**，越界 1 字节。
- “line too long!” 的检查是 `rcv_len == NR_SHELL_MAX_LINE_SZ - 2`（78），理论上会挡住第 79 个字符；但若 `rcv_len` 因其它 bug 或内存被踩而变成 79，下一次就会写 `line[80]`。
- 若链接顺序是：**某 80 字节的 buffer 紧挨在 `shell_mailbox_buf` 前面**，则 `line[80] = '\0'` 会写坏下一块的首字节；若写的是 `'e'`（例如 `line[cursor_pos] = c` 且 cursor_pos==80），就会得到 101。
- 当前工程里 `shell_uart_task.c` 在 `nr_micro_shell_core.c` 之前链接，.bss 顺序上 `shell_mailbox_buf` 在 `_default_sh` 之前，所以 `_default_sh.line[80]` 不会直接落在 `shell_mailbox_buf[0]`；但若中间还有其它小的 .bss（如 port 里的变量），或链接顺序/对齐导致“紧邻”，仍有可能在越界时踩到邮箱。

**结论：**  
若存在让 `rcv_len` 或 `cursor_pos` 到 80 的路径（或这两个被踩成 80），且 .bss 上某块紧挨在邮箱前，则 `line[80]` 的越界写可能把 `shell_mailbox_buf[0]` 写成 `'\0'` 或 `'e'`，从而出现 len=0 或 len=101。概率低于栈溢出，但值得在 shell 里加防护（见下）。

---

### 3. 其它 .bss 缓冲区溢出或野指针写

- 若某 .bss 缓冲区（如 UART ring、其它任务的静态 buffer）在链接顺序上紧挨 `shell_mailbox_buf`，且存在多写 1 字节且该字节为 0x65 的 bug，也会得到 len=101。
- 需要结合 map 文件看 `shell_mailbox_buf` 前后到底是谁，再查是否有写越界。

---

## 建议验证与加固

1. **栈（优先）**
   - 保留并观察 `stack_fill_canary()` / `stack_free_bytes()`：若在出现 len=101 前/时 `stack_free_bytes()` 已很小或 canary 被破坏，可基本确认栈溢出。
   - 保持 `_Min_Stack_Size` 至少 0x800；若加大栈后问题消失，可反证栈是根因。

2. **Shell 防护（防 line 越界）**
   - 在 `normal_key_func` 里在写 `sh->line[sh->rcv_len] = '\0'` 前加：
     - `if (sh->rcv_len >= NR_SHELL_MAX_LINE_SZ) { ...; return 0; }`，避免 `rcv_len` 到 80 时写 `line[80]`。
   - 对 `cursor_pos` 做类似上限保护，避免 `line[cursor_pos] = c` 在 cursor_pos==80 时越界。

3. **定位“谁写的 101”**
   - 在 `shell_mailbox_buf` 附近加只读/可写 guard 或 canary（如固定魔数），定期检查是否被改，缩小是栈还是 .bss 溢出。
   - 用链接脚本或 map 确认 `shell_mailbox_buf` 前后符号，看是否有 80 字节级 buffer 紧邻。

4. **已做的防护**
   - 在 `shell_task` 里对 `recv.len` 做 `min(recv.len, NR_SHELL_MAX_LINE_SZ)`，避免 101 导致越界读和继续灌 shell，缓解现象；根因仍按上面 1～3 排查。

---

## 小结

| 推测根因                         | 可能性 | 关键证据方向                          |
|----------------------------------|--------|----------------------------------------|
| 栈溢出写坏 .bss，踩到 mailbox   | 高     | stack_free 很小 / canary 坏；加大栈后消失 |
| shell line[80] 越界写（链接相邻）| 中     | 查 map；加固 rcv_len/cursor_pos 上限   |
| 其它 .bss 溢出/野指针           | 低     | map + guard/canary 定位                |

当前最合理的解释是：**栈溢出** 导致向下写入了 .bss，其中某次写入了 0x65，恰好落在 `shell_mailbox_buf[0]`，从而出现 **recv.len = 101**。
