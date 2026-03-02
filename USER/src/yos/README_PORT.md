# Y_OS 移植指南

## 概述

Y_OS 通过硬件抽象层（HAL）实现跨平台移植。移植到新平台时，只需实现 HAL 接口即可。

## 硬件抽象层接口

所有 HAL 接口定义在 `event_os/yos_hal.h` 中：

### 1. 系统时钟接口

```c
uint32_t Yos_hal_get_tick_us(void);
```

**功能**：返回系统启动以来的微秒数

**要求**：
- 必须使用单调时钟（不受系统时间调整影响）
- 精度至少达到微秒级
- 首次调用返回 0

**示例实现**（Linux）：
```c
uint32_t Yos_hal_get_tick_us(void)
{
    struct timespec ts;
    static long long source_usec = 0;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    // ... 实现细节
}
```

### 2. 系统休眠接口

```c
void Yos_hal_sleep_us(uint32_t us);
```

**功能**：系统进入低功耗休眠模式

**要求**：
- 休眠时间精度至少达到毫秒级
- 休眠期间系统进入低功耗模式
- 可以被外部事件唤醒

**示例实现**（Linux）：
```c
void Yos_hal_sleep_us(uint32_t us)
{
    struct timespec req;
    req.tv_sec = us / 1000000;
    req.tv_nsec = (us % 1000000) * 1000;
    nanosleep(&req, NULL);
}
```

### 3. 临界区保护接口

```c
uint32_t Yos_hal_enter_critical(void);
void Yos_hal_exit_critical(uint32_t state);
```

**功能**：进入/退出临界区，保护共享资源

**要求**：
- `enter_critical` 禁用中断（或等效机制）
- `exit_critical` 恢复之前的中断状态
- 必须支持嵌套调用

**示例实现**（嵌入式）：
```c
uint32_t Yos_hal_enter_critical(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

void Yos_hal_exit_critical(uint32_t state)
{
    __set_PRIMASK(state);
}
```

### 4. 系统初始化接口

```c
void Yos_hal_init(void);
```

**功能**：初始化硬件相关资源

**要求**：
- 初始化系统时钟
- 初始化低功耗相关硬件
- 其他平台相关的初始化

## 移植步骤

### 步骤 1：创建平台目录

在 `event_os/port/` 下创建新平台目录，例如：
```
event_os/port/
  ├── linux/
  │   └── yos_hal_port.c
  └── stm32/
      └── yos_hal_port.c
```

### 步骤 2：实现 HAL 接口

创建 `yos_hal_port.c` 文件，实现所有 HAL 接口：

```c
#include "yos_hal.h"

void Yos_hal_init(void)
{
    // 平台相关初始化
}

uint32_t Yos_hal_get_tick_us(void)
{
    // 实现系统时钟
}

void Yos_hal_sleep_us(uint32_t us)
{
    // 实现系统休眠
}

uint32_t Yos_hal_enter_critical(void)
{
    // 实现临界区保护
}

void Yos_hal_exit_critical(uint32_t state)
{
    // 恢复中断状态
}
```

### 步骤 3：更新编译配置

在 Makefile 或项目配置中添加平台相关的编译选项：

```makefile
# 选择平台
PLATFORM = linux
# PLATFORM = stm32

CFLAGS += -Ievent_os/port/$(PLATFORM)
SRCS += event_os/port/$(PLATFORM)/yos_hal_port.c
```

### 步骤 4：测试验证

1. 编译项目确保无错误
2. 运行基本任务测试
3. 测试信号量和互斥量功能
4. 测试低功耗休眠功能

## 平台特定注意事项

### Linux 平台

- 使用 `CLOCK_MONOTONIC` 获取系统时钟
- 使用 `nanosleep()` 实现休眠
- 使用信号屏蔽模拟临界区

### STM32 平台

- 使用 SysTick 或硬件定时器实现系统时钟
- 使用 `__WFI()` 或 `__WFE()` 进入低功耗模式
- 使用 `__disable_irq()` / `__enable_irq()` 实现临界区

### 其他嵌入式平台

- 根据平台特性选择合适的时钟源
- 实现平台特定的低功耗模式
- 使用平台提供的中断控制接口

## 常见问题

### Q: 系统时钟精度不够怎么办？

A: 可以降低精度要求，在 `Yos_hal_get_tick_us()` 中返回毫秒级时间戳，然后乘以 1000。

### Q: 如何实现可唤醒的低功耗休眠？

A: 在 `Yos_hal_sleep_us()` 中配置唤醒源（如定时器、GPIO中断等），休眠后等待唤醒事件。

### Q: 临界区保护是否必须？

A: 如果系统是单线程的，可以简化实现，但建议保留接口以便后续扩展。

## 参考实现

- Linux 平台实现：`event_os/port/linux/yos_hal_port.c`
- 更多平台实现示例请参考项目文档

