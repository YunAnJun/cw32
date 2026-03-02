/**
 * @file yos_hal_port.c
 * @brief Linux 平台硬件抽象层实现
 * @details 实现 Linux 平台下的系统时钟、休眠和临界区保护
 * 
 * @author yun_an
 * @date 2025-01-XX
 * @version 2.0
 * 
 * @copyright Copyright (c) 2025
*/

#include "yos_hal.h"
#include <time.h>
#include <unistd.h>
#include <signal.h>
#include <stdio.h>

/** @brief 系统启动时的基准时间（微秒） */
static long long source_usec = 0;

/** @brief 初始化标志 */
static int initialized = 0;

/**
 * @brief 初始化硬件抽象层（Linux 平台）
 * @details Linux 平台无需特殊硬件初始化，仅设置标志位
 */
void Yos_hal_init(void)
{
    initialized = 1;
}

/**
 * @brief 获取系统时钟（Linux 平台）
 * @return 系统启动以来的微秒数
 * @details 使用 CLOCK_MONOTONIC 获取单调时钟，不受系统时间调整影响
 */
uint32_t Yos_hal_get_tick_us(void)
{
    struct timespec ts;
    uint32_t current_time;
    
    clock_gettime(CLOCK_MONOTONIC, &ts);
    
    if (!initialized || source_usec == 0) {
        // 首次调用，记录基准时间
        source_usec = ts.tv_sec * 1000000LL + ts.tv_nsec / 1000;
        current_time = 0;
        initialized = 1;
    } else {
        // 计算相对时间
        current_time = (uint32_t)(ts.tv_sec * 1000000LL + ts.tv_nsec / 1000 - source_usec);
    }
    
    return current_time;
}

/**
 * @brief 系统休眠（Linux 平台）
 * @param us 休眠时间（微秒）
 * @details 使用 nanosleep() 实现精确休眠，如果被信号中断则继续休眠剩余时间
 */
void Yos_hal_sleep_us(uint32_t us)
{
    struct timespec req;
    struct timespec rem;
    
    req.tv_sec = us / 1000000;
    req.tv_nsec = (us % 1000000) * 1000;
    
    // 如果被信号中断，继续休眠剩余时间
    while (nanosleep(&req, &rem) == -1) {
        req = rem;
    }
}

// Linux平台：使用静态变量存储信号集（简化实现）
static sigset_t saved_sigset;

uint32_t Yos_hal_enter_critical(void)
{
    // Linux平台：使用信号屏蔽模拟临界区
    sigset_t new_set;
    sigfillset(&new_set);
    sigprocmask(SIG_BLOCK, &new_set, &saved_sigset);
    return 0;  // 返回值不使用
}

void Yos_hal_exit_critical(uint32_t state)
{
    // Linux平台：恢复信号屏蔽
    (void)state;  // 未使用参数
    sigprocmask(SIG_SETMASK, &saved_sigset, NULL);
}

