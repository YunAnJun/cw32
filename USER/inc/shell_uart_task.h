/**
 * @file shell_uart_task.h
 * @brief 串口终端任务：UART 接收线程 + Shell 解析线程（基于 Y_OS + lwrb + nr_micro_shell）
 */
#ifndef SHELL_UART_TASK_H
#define SHELL_UART_TASK_H

#include "pt.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 初始化 Shell 串口：lwrb、信号量、邮箱、Shell、使能 UART 接收中断
 * @note 在 main 中 Yos_start() 之前调用
 */
void shell_uart_init(void);

/**
 * @brief UART 接收中断中调用：读一字节写入 lwrb 并 post 信号量
 * @note 由 UART1_IRQHandler 调用
 */
void shell_uart_rx_irq_handler(void);

/**
 * @brief UART 接收线程（等信号量 -> 500ms -> 读 lwrb -> 发邮箱）
 */
char uart_rx_pt_task(struct pt *pt);

/**
 * @brief Shell 终端线程（等邮箱 -> 解析并回复）
 */
char shell_pt_task(struct pt *pt);

#ifdef __cplusplus
}
#endif

#endif /* SHELL_UART_TASK_H */
