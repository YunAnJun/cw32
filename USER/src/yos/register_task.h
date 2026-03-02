/**
 * @file register_task.h
 * @brief 任务注册和管理接口
 * @details 定义任务元素结构体和任务数组
 * 
 * @author yun_an
 * @date 2025-01-XX
 * @version 2.0
 * 
 * @copyright Copyright (c) 2025
*/

#ifndef REGISTER_TASK_H
#define REGISTER_TASK_H

#include <stdio.h>
#include <stdint.h>
#include "pt.h"

/**
 * @brief 任务元素结构体
 * @details 描述一个 protothread 任务的所有信息
 */
struct task_element
{
	struct pt pt_node;              /**< Protothread 控制节点 */
	char (*function)(struct pt *pt); /**< 任务函数指针 */
	const char *name;                /**< 任务名称（用于调试） */
	uint32_t start_time;            /**< 延时开始时间（微秒） */
	uint32_t delay_time;            /**< 延时时间（微秒） */
};

/** @brief UART 唤醒引脚定义（已废弃，保留用于兼容） */
#define UART_WAKEUP_PAD	GPIO_PA0

/** @brief 任务数组（在 register_task.c 中定义） */
extern struct task_element task_array[];

/** @brief 任务总数（自动计算） */
extern const unsigned char task_count;

/** @brief 获取系统时钟（微秒），PT_WAIT_MS 等依赖此接口 */
unsigned int Yos_get_tick(void);

#endif

