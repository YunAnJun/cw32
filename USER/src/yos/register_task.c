/**
 * @file register_task.c
 * @brief 任务注册和管理实现
 * @details 实现任务数组定义、低功耗休眠和系统时钟接口
 * 
 * @author yun_an
 * @date 2025-01-XX
 * @version 2.0
 * 
 * @copyright Copyright (c) 2025
 * 
 * @note 使用低功耗定时器实现休眠，无需 systick 中断和补偿
*/
#include "register_task.h"
#include "task_config.h"
#include "yos_hal.h"

#if LED_TASK
#include "led_task.h"
#endif

#if UART_TASK
#include "uart_task.h"
#endif

#if SHELL_UART_TASK
#include "shell_uart_task.h"
#endif

#if SEM_TASK
#include "sem_task.h"
#endif

#if PT_MACRO_DEMO
#include "pt_macro_demo.h"
#endif

#if PT_SEM_TEST
#include "pt_sem_test.h"
#endif

/**
 * @brief 系统休眠（兼容旧接口）
 * @param tick 休眠时间（微秒）
 * @note 此函数是 Yos_hal_sleep_us() 的包装，用于向后兼容
 */
void Yos_sleep(uint32_t tick)
{
    Yos_hal_sleep_us(tick);
}

/**
 * @brief 获取系统时钟（兼容旧接口）
 * @return 系统启动以来的微秒数
 * @note 此函数是 Yos_hal_get_tick_us() 的包装，用于向后兼容
 */
unsigned int Yos_get_tick(void)
{
    return Yos_hal_get_tick_us();
}



static char sleep_task(struct pt *pt)
{
    uint32_t now_tick;
    uint32_t sleep_tick = 0xffffffff;
    PT_BEGIN(pt);
    //如果thread_status为1，说明有任务需要处理，不进入休眠，直接返回
    if(thread_status == SCHEDULE_ACTIVE)
        return PT_WAITING;

    now_tick = Yos_get_tick();
    //需要找出所有的定时器任务中最短定时的那个
    for(int i = 0; i < task_count; i++)
    {
        if(task_array[i].delay_time)
        {
            uint32_t remaining = task_array[i].delay_time + task_array[i].start_time;
            if (remaining > now_tick) {
                uint32_t diff = remaining - now_tick;
                if (diff < sleep_tick) {
                    sleep_tick = diff;
                }
            }
        }
    }
    
    // 如果没有定时任务，不进入休眠（或者可以设置一个默认值）
    if (sleep_tick == 0xffffffff) {
        sleep_tick = 10000;  // 默认休眠10ms
    }
    
    #if DEBUG_LOG
        printf("the sleep is %d us\n", sleep_tick);
    #endif
    Yos_sleep(sleep_tick);
    thread_status = SCHEDULE_ACTIVE;
    PT_END(pt);
}



struct task_element task_array[] =
{
    #if LED_TASK
    { .function = led1_task,   .name = "led1_task" },
    { .function = led2_task,   .name = "led2_task" },
    #endif

    #if UART_TASK
    { .function = uart_task, .name = "uart_task" },
    #endif

    #if SHELL_UART_TASK
    { .function = uart_rx_pt_task, .name = "uart_rx" },
    { .function = shell_pt_task,   .name = "shell" },
    #endif

    #if PT_SEM_TEST
    { .function = pt_sem_waiter_task,  .name = "pt_sem_waiter" },
    { .function = pt_sem_poster_task, .name = "pt_sem_poster" },
    #endif

    #if SEM_TASK
    { .function = sem1_task, .name = "sem1_task" },
    { .function = sem2_task, .name = "sem2_task" },
    #endif

    #if PT_MACRO_DEMO
    { .function = sem_macro_task, .name = "sem_macro_task" },
    { .function = sem_sender_task, .name = "sem_sender_task" },
    { .function = mutex_macro_task, .name = "mutex_macro_task" },
    { .function = event_macro_task, .name = "event_macro_task" },
    { .function = event_sender_macro_task, .name = "event_sender_macro_task" },
    { .function = queue_macro_task, .name = "queue_macro_task" },
    { .function = queue_sender_macro_task, .name = "queue_sender_macro_task" },
    { .function = mailbox_macro_task, .name = "mailbox_macro_task" },
    { .function = mailbox_sender_macro_task, .name = "mailbox_sender_macro_task" },
    #endif
    
    #if PT_POWER_MANAGE
    { .function = sleep_task, .name = "sleep_task" },
    #endif
};

const unsigned char task_count = sizeof(task_array) / sizeof(struct task_element);
