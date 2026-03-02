/**
 * @file pt_module.h
 * @brief Y_OS 核心模块接口定义
 * @details 提供系统启动、初始化和时间管理接口
 * 
 * @author yun_an
 * @date 2025-01-XX
 * @version 2.0
 * 
 * @copyright Copyright (c) 2025
*/

#ifndef PT_MODULE_H
#define PT_MODULE_H

#include "pt.h"

/**
 * @brief 启动 Y_OS 系统
 * @details 初始化所有任务并开始调度循环，此函数不会返回
 * @note 必须在所有任务注册完成后调用
 */
void Yos_start(void);

/**
 * @brief 初始化 Y_OS 系统
 * @details 初始化所有已注册的 protothread 任务
 */
void Yos_init(void);

/**
 * @brief 获取系统时钟（微秒）
 * @return 系统启动以来的微秒数
 * @note 使用单调时钟，不受系统时间调整影响
 */
unsigned int Yos_get_tick(void);

/**
 * @brief 增加系统时钟（已废弃）
 * @param tick_increase 增加的时钟数
 * @note 此函数已废弃，系统时钟由硬件抽象层管理
 * @deprecated 使用 Yos_hal_get_tick_us() 替代
 */
void Yos_increase_tick(unsigned int tick_increase);

#define WAIT_TIMEOUT(expr, ms)             \
    ({                                                            \
        uint32_t __start_tick = Yos_get_tick();                    \
        uint8_t __result = 1;                                     \
        uint32_t timeout = (ms) * 1000 * 16;                    \
        while (Yos_get_tick() - __start_tick < timeout) {     \
            if (expr) {                                           \
                __result = 0;                                     \
                break;                                            \
            }                                                     \
        }                                                         \
        __result;  /* 返回值：1 = 成功，0 = 超时 */              \
    })

#endif

