/**
 * @file yos_hal_port.c
 * @brief CW32F030 平台硬件抽象层实现
 * @details 实现系统时钟、休眠和临界区保护接口，供 Y_OS 使用
 */

#include "yos_hal.h"
#include "main.h"
#include "cw32f030_systick.h"

/**
 * @brief 初始化硬件抽象层（CW32F030 平台）
 * @note 时钟、SysTick 等已经在 main.c 中配置完成，这里通常不需要额外初始化
 */
void Yos_hal_init(void)
{
    /* 如需低功耗或额外外设初始化，可在此补充 */
}

/**
 * @brief 获取系统时钟（微秒）
 * @return 自系统启动以来的时间（微秒）
 * @note 本实现基于 1ms Tick，将毫秒转换为微秒，精度为毫秒级
 */
uint32_t Yos_hal_get_tick_us(void)
{
    /* GetTick() 在 cw32f030_systick.c 中，返回毫秒计数 */
    return GetTick() * 1000U;
}

/**
 * @brief 系统休眠（微秒），进入 CPU Sleep（WFI）以降低功耗
 * @param us 休眠时间（微秒）
 * @note 与 sleep_task 配合：调度器空闲时在此进入 Sleep，由 SysTick（1ms）或其它中断唤醒
 * @note 使用 WFI 循环，在等待期间 CPU 停转，仅遇中断唤醒再判断是否到点
 */
void Yos_hal_sleep_us(uint32_t us)
{
    uint32_t ms = (us + 999U) / 1000U; /* 向上取整到毫秒 */
    if (ms == 0U)
    {
        return;
    }
    uint32_t wake_tick = GetTick() + ms;
    while (GetTick() < wake_tick)
    {
        __WFI(); /* 进入 Sleep，由 SysTick / UART / GPIO 等中断唤醒 */
    }
}

/**
 * @brief 进入临界区（关中断）
 * @return 进入临界区前的 PRIMASK 状态
 *
 * @note 基于 Cortex-M0+ 内核，使用 CMSIS 提供的 PRIMASK 访问接口：
 *       __get_PRIMASK() / __disable_irq() / __set_PRIMASK()
 */
uint32_t Yos_hal_enter_critical(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

/**
 * @brief 退出临界区（恢复中断状态）
 * @param state 进入临界区前保存的 PRIMASK 状态
 */
void Yos_hal_exit_critical(uint32_t state)
{
    __set_PRIMASK(state);
}


