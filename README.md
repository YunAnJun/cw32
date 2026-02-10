# CW32F030 GCC 工程例程

这是一个基于 GCC 工具链的 CW32F030 微控制器工程模板。

## 目录结构

```
demo/
├── USER/              # 用户代码目录
│   ├── src/          # 用户源文件
│   │   ├── main.c
│   │   └── interrupts_cw32f030.c
│   └── inc/          # 用户头文件
│       ├── main.h
│       └── interrupts_cw32f030.h
├── Libraries/         # 标准外设库（完整库文件，仅编译需要的部分）
│   ├── src/          # 库源文件（包含所有 24 个外设驱动源文件）
│   │   ├── system_cw32f030.c
│   │   ├── cw32f030_rcc.c
│   │   ├── cw32f030_gpio.c
│   │   ├── cw32f030_flash.c
│   │   └── ... (其他外设驱动文件，可在 Makefile 中按需添加)
│   └── inc/          # 库头文件（包含所有外设驱动头文件）
│       ├── cw32f030.h
│       ├── system_cw32f030.h
│       ├── cw32f030_*.h (所有外设头文件)
│       └── CMSIS/    # CMSIS 核心文件（已包含，工程可独立编译）
│           ├── core_cm0plus.h
│           ├── cmsis_gcc.h
│           ├── cmsis_compiler.h
│           ├── cmsis_version.h
│           └── mpu_armv7.h
├── Startup/          # 启动文件
│   └── startup_cw32f030.s
├── Linker/           # 链接脚本
│   └── CW32F030.ld
├── Makefile          # 编译脚本
└── README.md         # 本文件
```

## 硬件要求

- CW32F030 系列微控制器
- 支持 SWD 调试接口的调试器（如 J-Link、ST-Link 等）

## 软件要求

### 必需工具

1. **ARM GCC 工具链**
   - 推荐使用 ARM GNU Toolchain
   - 下载地址: https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain/gnu-rm
   - 确保 `arm-none-eabi-gcc` 在系统 PATH 中

2. **Make**
   - Linux: 通常已预装
   - Windows: 需要安装 MinGW 或使用 WSL

### 工程独立性

本工程已包含所有必要的文件，可以独立编译，无需依赖外部路径：
- ✅ CMSIS 核心文件已包含在 `Libraries/inc/CMSIS/` 目录
- ✅ **完整标准外设库**已包含在 `Libraries/` 目录（24 个外设驱动源文件 + 26 个头文件）
- ✅ 所有路径均为相对路径
- ✅ 只有需要的库文件会被编译（在 Makefile 的 `C_SOURCES` 中指定）

### 可选工具

- **OpenOCD**: 用于调试和烧录
- **GDB**: 用于调试

## 配置说明

### 配置编译器路径（可选）

如果 ARM GCC 工具链不在系统 PATH 中，可以在 Makefile 中设置 `GCC_PATH`：

```makefile
GCC_PATH = /path/to/gcc-arm-none-eabi/bin
```

或者在编译时指定：

```bash
make GCC_PATH=/path/to/gcc-arm-none-eabi/bin
```

## 编译工程

### 基本编译

在 `demo` 目录下执行：

```bash
make
```

### 清理编译文件

```bash
make clean
```

### 调试模式编译

默认已启用调试模式（`DEBUG = 1`），如需关闭，编辑 Makefile 修改：

```makefile
DEBUG = 0
```

## 输出文件

编译成功后，在 `build/` 目录下会生成以下文件：

- `cw32f030_demo.elf` - ELF 格式可执行文件
- `cw32f030_demo.hex` - Intel HEX 格式文件（用于烧录）
- `cw32f030_demo.bin` - 二进制格式文件（用于烧录）
- `cw32f030_demo.map` - 内存映射文件

## 烧录程序

### 使用 OpenOCD

```bash
openocd -f interface/jlink.cfg -f target/cw32f030.cfg -c "program build/cw32f030_demo.hex verify reset exit"
```

### 使用 J-Flash

1. 打开 J-Flash
2. 选择目标芯片 CW32F030
3. 加载 `build/cw32f030_demo.hex` 文件
4. 点击 "Program & Verify"

## 调试

### 使用 GDB + OpenOCD

1. 启动 OpenOCD：

```bash
openocd -f interface/jlink.cfg -f target/cw32f030.cfg
```

2. 在另一个终端启动 GDB：

```bash
arm-none-eabi-gdb build/cw32f030_demo.elf
(gdb) target remote localhost:3333
(gdb) monitor reset halt
(gdb) load
(gdb) continue
```

## 添加新的源文件

### 添加用户源文件

1. 将 `.c` 文件放入 `USER/src/` 目录
2. 将 `.h` 文件放入 `USER/inc/` 目录
3. 在 `Makefile` 的 `C_SOURCES` 中添加源文件路径：

```makefile
C_SOURCES += \
USER/src/your_file.c
```

### 使用标准外设库

**注意**：所有标准外设库文件已经包含在 `Libraries/` 目录中，无需复制。

1. 所有库源文件已在 `Libraries/src/` 目录（24 个文件）
2. 所有库头文件已在 `Libraries/inc/` 目录（26 个文件）
3. 只需在 `Makefile` 的 `C_SOURCES` 中添加需要编译的源文件：

```makefile
# 例如，要使用 UART 功能，添加：
C_SOURCES += \
Libraries/src/cw32f030_uart.c

# 例如，要使用 SPI 功能，添加：
C_SOURCES += \
Libraries/src/cw32f030_spi.c
```

**可用的外设驱动文件**：
- `cw32f030_adc.c` - ADC 驱动
- `cw32f030_atim.c` - 高级定时器
- `cw32f030_awt.c` - 自动唤醒定时器
- `cw32f030_btim.c` - 基础定时器
- `cw32f030_crc.c` - CRC 计算
- `cw32f030_dma.c` - DMA 驱动
- `cw32f030_flash.c` - Flash 驱动
- `cw32f030_gpio.c` - GPIO 驱动
- `cw32f030_gtim.c` - 通用定时器
- `cw32f030_i2c.c` - I2C 驱动
- `cw32f030_uart.c` - UART 驱动
- `cw32f030_spi.c` - SPI 驱动
- ... 等等（共 24 个驱动文件）

## 内存配置

当前内存配置（在 `Linker/CW32F030.ld` 中定义）：

- **Flash**: 0x00000000 - 0x0000FFFF (64KB)
- **RAM**: 0x20000000 - 0x20001FFF (8KB)
- **Stack Size**: 1KB (0x400)
- **Heap Size**: 512B (0x200)

如需修改，请编辑 `Linker/CW32F030.ld` 文件。

## 常见问题

### 1. 编译错误：找不到头文件

- 检查 `Makefile` 中的 `C_INCLUDES` 路径是否正确
- 确保标准外设库路径配置正确

### 2. 链接错误：未定义的引用

- 检查是否在 `C_SOURCES` 中添加了所有需要的源文件
- 检查链接脚本中的内存配置是否正确

### 3. 程序无法运行

- 检查启动文件是否正确初始化了堆栈指针
- 检查链接脚本中的内存地址是否正确
- 确认烧录地址是否正确（应为 0x00000000）

## 许可证

本工程基于 CW32F030 标准外设库，遵循原库的许可证条款。

## 参考资源

- [CW32F030 数据手册](https://www.whxy.com/)
- [ARM Cortex-M0+ 技术参考手册](https://developer.arm.com/documentation/ddi0484/)
- [GNU ARM Embedded Toolchain](https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain/gnu-rm)

## 更新日志

- **V1.0** (2024-01-01)
  - 初始版本
  - 支持基本的编译和链接
  - 包含 GPIO 闪烁示例

