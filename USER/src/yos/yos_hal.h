/**
 * @file yos_hal.h
 * @brief 硬件抽象层（HAL）接口定义
 * @details 提供跨平台的硬件接口，用于系统移植
 * 
 * @author yun_an
 * @date 2025-01-XX
 * @version 2.0
 * 
 * @copyright Copyright (c) 2025
 * 
 * @note 移植到新平台时，需要在 event_os/port/<platform>/ 目录下实现所有接口
 * @see event_os/README_PORT.md 查看详细移植指南
*/

#ifndef YOS_HAL_H
#define YOS_HAL_H

#include <stdint.h>

/**
 * @brief 获取系统时钟（微秒）
 * @return 系统启动以来的微秒数
 * @note 必须使用单调时钟（monotonic clock），不受系统时间调整影响
 * @note 首次调用返回 0，后续调用返回相对时间
 */
uint32_t Yos_hal_get_tick_us(void);

/**
 * @brief 系统进入低功耗休眠
 * @param us 休眠时间（微秒）
 * @note 休眠期间系统进入低功耗模式，可被外部事件唤醒
 * @note 实际休眠时间可能略长于请求时间（取决于平台精度）
 */
void Yos_hal_sleep_us(uint32_t us);

/**
 * @brief 进入临界区（禁用中断）
 * @return 返回之前的中断状态，用于恢复
 * @note 必须与 Yos_hal_exit_critical() 配对使用
 * @note 支持嵌套调用
 */
uint32_t Yos_hal_enter_critical(void);

/**
 * @brief 退出临界区（恢复中断）
 * @param state 之前保存的中断状态（由 Yos_hal_enter_critical() 返回）
 * @note 必须与 Yos_hal_enter_critical() 配对使用
 */
void Yos_hal_exit_critical(uint32_t state);

/**
 * @brief 初始化硬件抽象层
 * @details 初始化系统时钟、低功耗相关硬件等
 * @note 在 Yos_start() 中自动调用，通常不需要手动调用
 */
void Yos_hal_init(void);

#endif /* YOS_HAL_H */

