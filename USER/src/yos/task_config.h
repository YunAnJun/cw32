/**
 * @file task_config.h
 * @brief Y_OS 任务配置开关
 * @details 通过宏控制各类演示任务的启用与否
 */

#ifndef TASK_CONFIG_H
#define TASK_CONFIG_H

/* 调试日志开关 */
#define DEBUG_LOG       0

/* 各类 Demo 任务开关（当前工程未集成 Demo 源码，全部关闭以保证可编译） */
#define LED_TASK        0
#define UART_TASK       0
#define SEM_TASK        0
#define PT_MACRO_DEMO   0

/* PT_SEM_WAIT / PT_SEM_POST 简单测试（一发一收） */
#define PT_SEM_TEST     1

/* 串口终端命令行（UART 中断 + lwrb + 邮箱 + nr_micro_shell） */
#define SHELL_UART_TASK 1

/* 低功耗管理任务：空闲时进入 Sleep（WFI），由 SysTick/按键/串口等唤醒 */
#define PT_POWER_MANAGE 1

#endif /* TASK_CONFIG_H */


