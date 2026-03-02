/**
 * @file pt_module.c
 * @brief Y_OS 核心模块实现
 * @details 实现系统调度器和任务管理
 * 
 * @author yun_an
 * @date 2025-01-XX
 * @version 2.0
 * 
 * @copyright Copyright (c) 2025
*/
#include "task_config.h"
#include "pt_module.h"
#include "register_task.h"
#include "yos_hal.h"
#include "register_task.h"

/** @brief 线程调度状态：1=活跃，0=空闲 */
unsigned char thread_status = 1;

/** @brief 任务总数（外部定义） */
extern const unsigned char task_count;

/** @brief 系统时钟计数器（已废弃，保留用于兼容） */
unsigned int Yos_tick = 0;

/**
 * @brief 初始化所有已注册的 protothread 任务
 * @details 遍历任务数组，初始化每个任务的 protothread 控制结构
 * @note 此函数在 Yos_start() 中自动调用，通常不需要手动调用
 */
void Yos_init(void)
{
    for(int i = 0; i < task_count; i++)
    {
        PT_INIT(&(task_array[i].pt_node));
    }
}


/**
 * @brief 启动 Y_OS 系统并进入调度循环
 * @details 执行以下步骤：
 *          1. 初始化硬件抽象层
 *          2. 初始化所有任务
 *          3. 进入无限循环，轮询执行所有任务
 * 
 * @note 此函数不会返回，系统将一直运行直到程序退出
 * @note 采用协作式调度，任务必须主动让出 CPU（返回 PT_WAITING）
 */
void Yos_start(void)
{
    Yos_hal_init();  // 初始化硬件抽象层
    Yos_init();      // 初始化所有任务
    
    while(1)
    {
        thread_status = SCHEDULE_IDLE;  // 标记为空闲状态
        
        // 轮询执行所有任务
        for(int i = 0; i < task_count; i++)
        {
            #if DEBUG_LOG
                printf("run task %d (%s)\r\n", i, task_array[i].name);
            #endif

            if (task_array[i].function != NULL) 
            {
                // 执行任务直到返回 PT_WAITING（让出 CPU）
                while(task_array[i].function(&(task_array[i].pt_node)) != PT_WAITING);
            }
            else 
            {
                printf("task %d is null!\r\n", i);
            }
        }
    }
}
