/**
 * @file pt.h
 * @brief Protothreads 核心实现和同步机制宏接口
 * @details 提供轻量级协程（protothreads）和完整的同步原语宏接口
 * 
 * @author Adam Dunkels <adam@sics.se> (原始实现)
 * @author yun_an (扩展和优化)
 * @date 2025-01-XX
 * @version 2.0
 * 
 * @copyright Copyright (c) 2004-2005, Swedish Institute of Computer Science
 * @copyright Copyright (c) 2025, yun_an
 * 
 * @details 此文件包含：
 *          - Protothreads 核心宏（PT_BEGIN, PT_END, PT_WAIT_UNTIL 等）
 *          - 延时宏（PT_WAIT_MS, PT_DELAY_US）
 *          - 信号量宏接口（PT_SEM_WAIT, PT_SEM_POST 等）
 *          - 互斥量宏接口（PT_MUTEX_LOCK, PT_MUTEX_UNLOCK 等）
 *          - 事件宏接口（PT_EVENT_SET, PT_EVENT_WAIT 等）
 *          - 消息队列宏接口（PT_QUEUE_SEND, PT_QUEUE_RECEIVE 等）
 *          - 邮箱宏接口（PT_MAILBOX_SEND, PT_MAILBOX_RECEIVE 等）
 * 
 * @note Protothreads 是基于本地延续（Local Continuations）的轻量级协程实现
 * @note 所有同步机制宏都使用 PT_WAIT_UNTIL 机制，自动让出 CPU
 */

#ifndef __PT_H__
#define __PT_H__

#include "lc.h"
#include "pt_module.h"
#include "yos_hal.h"  // 需要临界区保护
#include <string.h>   // 需要 memcpy
#include <stdint.h>

extern unsigned char thread_status;

/* ==================== 同步机制结构体定义 ==================== */

/**
 * @brief 信号量结构体
 */
struct yos_sem_s {
    uint32_t count;      /**< 当前计数值 */
    uint32_t max_count;  /**< 最大计数值 */
};
typedef struct yos_sem_s yos_sem_t;

/**
 * @brief 互斥量结构体
 */
struct yos_mutex_s {
    uint8_t locked;      /**< 是否已锁定（0=未锁定，1=已锁定） */
    struct pt *owner;    /**< 拥有者指针 */
};
typedef struct yos_mutex_s yos_mutex_t;

/**
 * @brief 事件组结构体
 */
struct yos_event_s {
    uint32_t events;     /**< 事件位掩码 */
};
typedef struct yos_event_s yos_event_t;

/**
 * @brief 消息队列结构体
 */
struct yos_queue_s {
    void *buffer;        /**< 队列缓冲区指针 */
    uint32_t item_size;  /**< 每个消息项的大小（字节） */
    uint32_t queue_size; /**< 队列容量（消息数量） */
    uint32_t head;       /**< 队列头索引 */
    uint32_t tail;       /**< 队列尾索引 */
    uint32_t count;      /**< 当前消息数量 */
};
typedef struct yos_queue_s yos_queue_t;

/**
 * @brief 邮箱结构体
 */
struct yos_mailbox_s {
    void *message;       /**< 消息缓冲区指针 */
    uint32_t message_size; /**< 消息大小（字节） */
    uint8_t valid;       /**< 消息是否有效（0=无效，1=有效） */
};
typedef struct yos_mailbox_s yos_mailbox_t;

struct pt {
  lc_t lc;
};

// #define PT_WAITING 0
// #define PT_YIELDED 1
// #define PT_EXITED  2
// #define PT_ENDED   3

enum pt_task_staus {
  PT_WAITING = 0,
  PT_YIELDED,
  PT_EXITED,
  PT_ENDED
};

#define PT_SEM_SUCCESSFUL 0
#define PT_SEM_TIMEOUT 1

enum pt_schedule_staus {
  SCHEDULE_IDLE = 0,
  SCHEDULE_ACTIVE,
};

/**
 * \name Initialization
 * @{
 */

/**
 * Initialize a protothread.
 *
 * Initializes a protothread. Initialization must be done prior to
 * starting to execute the protothread.
 *
 * \param pt A pointer to the protothread control structure.
 *
 * \sa PT_SPAWN()
 *
 * \hideinitializer
 */
#define PT_INIT(pt)   LC_INIT((pt)->lc)
#define PT_DELAY_JUDGE  (Yos_get_tick() - ((struct task_element*)pt)->start_time >= ((struct task_element*)pt)->delay_time)

/** @} */

/**
 * @brief 毫秒级延时（阻塞，让出CPU）
 * @param pt protothread指针
 * @param ms 延时时间（毫秒）
 */
#define PT_WAIT_MS(pt, ms)                         \
    do {                                           \
        ((struct task_element*)pt)->start_time = Yos_get_tick();          \
        ((struct task_element*)pt)->delay_time = ms * 1000;		\
        PT_WAIT_UNTIL(pt, PT_DELAY_JUDGE); \
        ((struct task_element*)pt)->delay_time = 0;		\
    } while (0)

/**
 * @brief 微秒级延时（忙等待，不让出CPU）
 * @param pt protothread指针
 * @param us 延时时间（微秒）
 * @note 适用于短延时，会占用CPU资源
 */
#define PT_DELAY_US(pt, us)                        \
    do {                                           \
        uint32_t __start = Yos_get_tick();         \
        while (Yos_get_tick() - __start < (us));   \
    } while (0)


#define PT_CREATE_SEM(flag)  unsigned char flag
#define PT_EXTERN_SEM(flag)  extern unsigned char flag
#define PT_CLEAR_SEM(flag)  flag = 0
#define PT_RELEASE(flag)      \
        do{		\
          thread_status = SCHEDULE_ACTIVE;	\
          flag = 1;		\
        }while (0)


/**
 * \name Declaration and definition
 * @{
 */

/**
 * Declaration of a protothread.
 *
 * This macro is used to declare a protothread. All protothreads must
 * be declared with this macro.
 *
 * \param name_args The name and arguments of the C function
 * implementing the protothread.
 *
 * \hideinitializer
 */
#define PT_THREAD(name_args) char name_args

/**
 * Declare the start of a protothread inside the C function
 * implementing the protothread.
 *
 * This macro is used to declare the starting point of a
 * protothread. It should be placed at the start of the function in
 * which the protothread runs. All C statements above the PT_BEGIN()
 * invokation will be executed each time the protothread is scheduled.
 *
 * \param pt A pointer to the protothread control structure.
 *
 * \hideinitializer
 */
#define PT_BEGIN(pt) { char PT_YIELD_FLAG = 1; LC_RESUME((pt)->lc)

/**
 * Declare the end of a protothread.
 *
 * This macro is used for declaring that a protothread ends. It must
 * always be used together with a matching PT_BEGIN() macro.
 *
 * \param pt A pointer to the protothread control structure.
 *
 * \hideinitializer
 */
#define PT_END(pt) LC_END((pt)->lc); PT_YIELD_FLAG = 0; \
                   PT_INIT(pt); return PT_ENDED; }

/** @} */

/**
 * \name Blocked wait
 * @{
 */

/**
 * Block and wait until condition is true.
 *
 * This macro blocks the protothread until the specified condition is
 * true.
 *
 * \param pt A pointer to the protothread control structure.
 * \param condition The condition.
 *
 * \hideinitializer
 */
#define PT_WAIT_UNTIL(pt, condition)	        \
  do {						\
    LC_SET((pt)->lc);				\
    if(!(condition)) {				\
      return PT_WAITING;			\
    }						\
  } while(0)


/**
 * @brief 等待条件满足（带超时）
 * @param pt protothread指针
 * @param condition 等待的条件
 * @param timeout_ms 超时时间（毫秒）
 * @param result 结果变量（PT_SEM_SUCCESSFUL 或 PT_SEM_TIMEOUT）
 */
#define PT_WAIT_UNTIL_TIMEOUT(pt, condition, timeout_ms, result)	        \
do {						\
  LC_SET((pt)->lc);				\
  if(timeout_ms != 0) {  \
    if (((struct task_element*)pt)->delay_time == 0) { \
      ((struct task_element*)pt)->start_time = Yos_get_tick(); \
      ((struct task_element*)pt)->delay_time = timeout_ms * 1000; \
    } \
    if(!(condition)) { \
      if (!PT_DELAY_JUDGE) { \
        return PT_WAITING; \
      } else { \
        result = PT_SEM_TIMEOUT; \
        ((struct task_element*)pt)->delay_time = 0; \
      } \
    } else { \
      result = PT_SEM_SUCCESSFUL; \
      ((struct task_element*)pt)->delay_time = 0; \
    } \
  } else {  \
    if(!(condition)) {				\
      return PT_WAITING;			\
    }						\
    result = PT_SEM_SUCCESSFUL;  \
  } \
} while(0)

/**
 * Block and wait while condition is true.
 *
 * This function blocks and waits while condition is true. See
 * PT_WAIT_UNTIL().
 *
 * \param pt A pointer to the protothread control structure.
 * \param cond The condition.
 *
 * \hideinitializer
 */
#define PT_WAIT_WHILE(pt, cond)  PT_WAIT_UNTIL((pt), !(cond))

/** @} */

/**
 * \name Hierarchical protothreads
 * @{
 */

/**
 * Block and wait until a child protothread completes.
 *
 * This macro schedules a child protothread. The current protothread
 * will block until the child protothread completes.
 *
 * \note The child protothread must be manually initialized with the
 * PT_INIT() function before this function is used.
 *
 * \param pt A pointer to the protothread control structure.
 * \param thread The child protothread with arguments
 *
 * \sa PT_SPAWN()
 *
 * \hideinitializer
 */
#define PT_WAIT_THREAD(pt, thread) PT_WAIT_WHILE((pt), PT_SCHEDULE(thread))

/**
 * Spawn a child protothread and wait until it exits.
 *
 * This macro spawns a child protothread and waits until it exits. The
 * macro can only be used within a protothread.
 *
 * \param pt A pointer to the protothread control structure.
 * \param child A pointer to the child protothread's control structure.
 * \param thread The child protothread with arguments
 *
 * \hideinitializer
 */
#define PT_SPAWN(pt, child, thread)		\
  do {						\
    PT_INIT((child));				\
    PT_WAIT_THREAD((pt), (thread));		\
  } while(0)

/** @} */

/**
 * \name Exiting and restarting
 * @{
 */

/**
 * Restart the protothread.
 *
 * This macro will block and cause the running protothread to restart
 * its execution at the place of the PT_BEGIN() call.
 *
 * \param pt A pointer to the protothread control structure.
 *
 * \hideinitializer
 */
#define PT_RESTART(pt)				\
  do {						\
    PT_INIT(pt);				\
    return PT_WAITING;			\
  } while(0)

/**
 * Exit the protothread.
 *
 * This macro causes the protothread to exit. If the protothread was
 * spawned by another protothread, the parent protothread will become
 * unblocked and can continue to run.
 *
 * \param pt A pointer to the protothread control structure.
 *
 * \hideinitializer
 */
#define PT_EXIT(pt)				\
  do {						\
    PT_INIT(pt);				\
    return PT_EXITED;			\
  } while(0)

/** @} */

/**
 * \name Calling a protothread
 * @{
 */

/**
 * Schedule a protothread.
 *
 * This function shedules a protothread. The return value of the
 * function is non-zero if the protothread is running or zero if the
 * protothread has exited.
 *
 * \param f The call to the C function implementing the protothread to
 * be scheduled
 *
 * \hideinitializer
 */
#define PT_SCHEDULE(f) ((f) < PT_EXITED)

/** @} */

/**
 * \name Yielding from a protothread
 * @{
 */

/**
 * Yield from the current protothread.
 *
 * This function will yield the protothread, thereby allowing other
 * processing to take place in the system.
 *
 * \param pt A pointer to the protothread control structure.
 *
 * \hideinitializer
 */
#define PT_YIELD(pt)				\
  do {						\
    PT_YIELD_FLAG = 0;				\
    LC_SET((pt)->lc);				\
    if(PT_YIELD_FLAG == 0) {			\
      return PT_YIELDED;			\
    }						\
  } while(0)

/**
 * \brief      Yield from the protothread until a condition occurs.
 * \param pt   A pointer to the protothread control structure.
 * \param cond The condition.
 *
 *             This function will yield the protothread, until the
 *             specified condition evaluates to true.
 *
 *
 * \hideinitializer
 */
#define PT_YIELD_UNTIL(pt, cond)		\
  do {						\
    PT_YIELD_FLAG = 0;				\
    LC_SET((pt)->lc);				\
    if((PT_YIELD_FLAG == 0) || !(cond)) {	\
      return PT_YIELDED;			\
    }						\
  } while(0)

/** @} */

/* ==================== 信号量宏接口 ==================== */

/**
 * @brief 初始化信号量
 * @param sem 信号量指针
 * @param init_cnt 初始计数值
 * @param max_cnt 最大计数值
 */
#define PT_SEM_INIT(sem, init_cnt, max_cnt)   \
    do {                                              \
        yos_sem_t *__sem_ptr = (sem);                \
        __sem_ptr->count = (init_cnt);               \
        __sem_ptr->max_count = (max_cnt);            \
    } while(0)

/**
 * @brief 等待信号量（阻塞）
 * @param pt protothread指针
 * @param sem 信号量指针
 * @details 在临界区内检查条件，确保原子操作
 */
#define PT_SEM_WAIT(pt, sem)                          \
    do {                                              \
        uint32_t __state;                             \
        uint8_t __got = 0;                             \
        PT_WAIT_UNTIL(pt, ({                          \
            __got = 0;                                 \
            __state = Yos_hal_enter_critical();        \
            if ((sem)->count > 0) {                    \
                (sem)->count--;                        \
                __got = 1;                             \
            }                                          \
            Yos_hal_exit_critical(__state);            \
            __got;                                     \
        }));                                           \
    } while(0)

/**
 * @brief 等待信号量（带超时）
 * @param pt protothread指针
 * @param sem 信号量指针
 * @param timeout_ms 超时时间（毫秒）
 * @param result 结果变量（PT_SEM_SUCCESSFUL 或 PT_SEM_TIMEOUT）
 */
#define PT_SEM_WAIT_TIMEOUT(pt, sem, timeout_ms, result) \
    do {                                                 \
        result = PT_SEM_TIMEOUT;                          \
        PT_WAIT_UNTIL_TIMEOUT(pt, ((sem)->count > 0), timeout_ms, result); \
        if (result == PT_SEM_SUCCESSFUL) {                \
            uint32_t __state = Yos_hal_enter_critical();  \
            (sem)->count--;                                \
            Yos_hal_exit_critical(__state);                \
        }                                                 \
    } while(0)

/**
 * @brief 释放信号量
 * @param sem 信号量指针
 */
#define PT_SEM_POST(sem)                               \
    do {                                               \
        uint32_t __state = Yos_hal_enter_critical();   \
        if ((sem)->count < (sem)->max_count) {         \
            (sem)->count++;                             \
            thread_status = SCHEDULE_ACTIVE;            \
        }                                               \
        Yos_hal_exit_critical(__state);                 \
    } while(0)

/* ==================== 互斥量宏接口 ==================== */

/**
 * @brief 初始化互斥量
 * @param mutex 互斥量指针
 */
#define PT_MUTEX_INIT(mutex)                          \
    do {                                              \
        (mutex)->locked = 0;                          \
        (mutex)->owner = NULL;                        \
    } while(0)

/**
 * @brief 获取互斥量（阻塞）
 * @param pt protothread指针
 * @param mutex 互斥量指针
 * @details 在临界区内检查条件，确保原子操作
 */
#define PT_MUTEX_LOCK(pt, mutex)                      \
    do {                                              \
        uint32_t __state;                              \
        uint8_t __got = 0;                             \
        PT_WAIT_UNTIL(pt, ({                          \
            __got = 0;                                 \
            __state = Yos_hal_enter_critical();        \
            if ((mutex)->locked == 0) {                \
                (mutex)->locked = 1;                   \
                (mutex)->owner = (pt);                 \
                __got = 1;                             \
            }                                          \
            Yos_hal_exit_critical(__state);            \
            __got;                                     \
        }));                                           \
    } while(0)

/**
 * @brief 获取互斥量（带超时）
 * @param pt protothread指针
 * @param mutex 互斥量指针
 * @param timeout_ms 超时时间（毫秒）
 * @param result 结果变量（PT_SEM_SUCCESSFUL 或 PT_SEM_TIMEOUT）
 */
#define PT_MUTEX_LOCK_TIMEOUT(pt, mutex, timeout_ms, result) \
    do {                                                      \
        result = PT_SEM_TIMEOUT;                              \
        PT_WAIT_UNTIL_TIMEOUT(pt, ((mutex)->locked == 0), timeout_ms, result); \
        if (result == PT_SEM_SUCCESSFUL) {                     \
            uint32_t __state = Yos_hal_enter_critical();       \
            (mutex)->locked = 1;                                \
            (mutex)->owner = (pt);                              \
            Yos_hal_exit_critical(__state);                     \
        }                                                      \
    } while(0)

/**
 * @brief 释放互斥量
 * @param mutex 互斥量指针
 */
#define PT_MUTEX_UNLOCK(mutex)                        \
    do {                                               \
        uint32_t __state = Yos_hal_enter_critical();   \
        (mutex)->locked = 0;                            \
        (mutex)->owner = NULL;                          \
        thread_status = SCHEDULE_ACTIVE;                \
        Yos_hal_exit_critical(__state);                 \
    } while(0)

/* ==================== 事件宏接口 ==================== */

/**
 * @brief 初始化事件组
 * @param event 事件组指针
 */
#define PT_EVENT_INIT(event)                          \
    do {                                              \
        (event)->events = 0;                         \
    } while(0)

/**
 * @brief 设置事件位
 * @param event 事件组指针
 * @param bits 要设置的事件位（位掩码）
 */
#define PT_EVENT_SET(event, bits)                     \
    do {                                               \
        uint32_t __state = Yos_hal_enter_critical();   \
        (event)->events |= (bits);                      \
        thread_status = SCHEDULE_ACTIVE;                \
        Yos_hal_exit_critical(__state);                 \
    } while(0)

/**
 * @brief 清除事件位
 * @param event 事件组指针
 * @param bits 要清除的事件位（位掩码）
 */
#define PT_EVENT_CLEAR(event, bits)                   \
    do {                                               \
        uint32_t __state = Yos_hal_enter_critical();   \
        (event)->events &= ~(bits);                     \
        Yos_hal_exit_critical(__state);                 \
    } while(0)

/**
 * @brief 等待事件（所有位都满足）
 * @param pt protothread指针
 * @param event 事件组指针
 * @param bits 要等待的事件位（位掩码）
 * @param clear 是否在成功后清除事件位（1=清除，0=不清除）
 * @details 在临界区内检查条件，确保原子操作
 */
#define PT_EVENT_WAIT(pt, event, bits, clear)         \
    do {                                               \
        uint32_t __state;                               \
        uint8_t __got = 0;                              \
        PT_WAIT_UNTIL(pt, ({                           \
            __got = 0;                                  \
            __state = Yos_hal_enter_critical();        \
            if (((event)->events & (bits)) == (bits)) { \
                if (clear) {                            \
                    (event)->events &= ~(bits);         \
                }                                       \
                __got = 1;                              \
            }                                           \
            Yos_hal_exit_critical(__state);              \
            __got;                                      \
        }));                                            \
    } while(0)

/**
 * @brief 等待任意事件位（OR模式）
 * @param pt protothread指针
 * @param event 事件组指针
 * @param bits 要等待的事件位（位掩码）
 * @param clear 是否在成功后清除匹配的事件位（1=清除，0=不清除）
 * @details 在临界区内检查条件，确保原子操作
 */
#define PT_EVENT_WAIT_ANY(pt, event, bits, clear)      \
    do {                                               \
        uint32_t __state;                               \
        uint32_t __matched = 0;                         \
        uint8_t __got = 0;                              \
        PT_WAIT_UNTIL(pt, ({                           \
            __got = 0;                                  \
            __matched = 0;                              \
            __state = Yos_hal_enter_critical();         \
            __matched = (event)->events & (bits);        \
            if (__matched != 0) {                        \
                if (clear) {                            \
                    (event)->events &= ~__matched;       \
                }                                       \
                __got = 1;                              \
            }                                           \
            Yos_hal_exit_critical(__state);              \
            __got;                                      \
        }));                                            \
    } while(0)

/**
 * @brief 等待事件（带超时）
 * @param pt protothread指针
 * @param event 事件组指针
 * @param bits 要等待的事件位（位掩码）
 * @param clear 是否在成功后清除事件位（1=清除，0=不清除）
 * @param timeout_ms 超时时间（毫秒）
 * @param result 结果变量（PT_SEM_SUCCESSFUL 或 PT_SEM_TIMEOUT）
 */
#define PT_EVENT_WAIT_TIMEOUT(pt, event, bits, clear, timeout_ms, result) \
    do {                                                                   \
        result = PT_SEM_TIMEOUT;                                           \
        PT_WAIT_UNTIL_TIMEOUT(pt, (((event)->events & (bits)) == (bits)), timeout_ms, result); \
        if (result == PT_SEM_SUCCESSFUL && clear) {                        \
            uint32_t __state = Yos_hal_enter_critical();                    \
            (event)->events &= ~(bits);                                     \
            Yos_hal_exit_critical(__state);                                 \
        }                                                                   \
    } while(0)

/* ==================== 消息队列宏接口 ==================== */

/**
 * @brief 初始化消息队列
 * @param queue 队列指针
 * @param buf 队列缓冲区指针
 * @param item_sz 每个消息项的大小（字节）
 * @param queue_sz 队列容量（消息数量）
 */
#define PT_QUEUE_INIT(queue, buf, item_sz, queue_sz) \
    do {                                              \
        yos_queue_t *__queue_ptr = (queue);           \
        __queue_ptr->buffer = (buf);                 \
        __queue_ptr->item_size = (item_sz);          \
        __queue_ptr->queue_size = (queue_sz);        \
        __queue_ptr->head = 0;                       \
        __queue_ptr->tail = 0;                       \
        __queue_ptr->count = 0;                      \
    } while(0)

/**
 * @brief 发送消息到队列（阻塞）
 * @param pt protothread指针
 * @param queue 队列指针
 * @param item 要发送的消息指针
 * @details 在临界区内检查条件，确保原子操作
 */
#define PT_QUEUE_SEND(pt, queue, item)                \
    do {                                               \
        uint32_t __state;                              \
        uint8_t __sent = 0;                            \
        PT_WAIT_UNTIL(pt, ({                           \
            __sent = 0;                                 \
            __state = Yos_hal_enter_critical();        \
            if ((queue)->count < (queue)->queue_size) { \
                void *__dest = (uint8_t *)(queue)->buffer + (queue)->tail * (queue)->item_size; \
                memcpy(__dest, (item), (queue)->item_size); \
                (queue)->tail = ((queue)->tail + 1) % (queue)->queue_size; \
                (queue)->count++;                       \
                thread_status = SCHEDULE_ACTIVE;        \
                __sent = 1;                            \
            }                                          \
            Yos_hal_exit_critical(__state);             \
            __sent;                                    \
        }));                                           \
    } while(0)

/**
 * @brief 从队列接收消息（阻塞）
 * @param pt protothread指针
 * @param queue 队列指针
 * @param item 接收消息的缓冲区指针
 * @details 在临界区内检查条件，确保原子操作
 */
#define PT_QUEUE_RECEIVE(pt, queue, item)             \
    do {                                                \
        uint32_t __state;                               \
        uint8_t __received = 0;                         \
        PT_WAIT_UNTIL(pt, ({                           \
            __received = 0;                             \
            __state = Yos_hal_enter_critical();         \
            if ((queue)->count > 0) {                   \
                void *__src = (uint8_t *)(queue)->buffer + (queue)->head * (queue)->item_size; \
                memcpy((item), __src, (queue)->item_size); \
                (queue)->head = ((queue)->head + 1) % (queue)->queue_size; \
                (queue)->count--;                        \
                thread_status = SCHEDULE_ACTIVE;         \
                __received = 1;                          \
            }                                           \
            Yos_hal_exit_critical(__state);              \
            __received;                                 \
        }));                                            \
    } while(0)

/**
 * @brief 发送消息到队列（带超时）
 * @param pt protothread指针
 * @param queue 队列指针
 * @param item 要发送的消息指针
 * @param timeout_ms 超时时间（毫秒）
 * @param result 结果变量（PT_SEM_SUCCESSFUL 或 PT_SEM_TIMEOUT）
 */
#define PT_QUEUE_SEND_TIMEOUT(pt, queue, item, timeout_ms, result) \
    do {                                                           \
        result = PT_SEM_TIMEOUT;                                   \
        PT_WAIT_UNTIL_TIMEOUT(pt, ((queue)->count < (queue)->queue_size), timeout_ms, result); \
        if (result == PT_SEM_SUCCESSFUL) {                          \
            uint32_t __state = Yos_hal_enter_critical();            \
            void *__dest = (uint8_t *)(queue)->buffer + (queue)->tail * (queue)->item_size; \
            memcpy(__dest, (item), (queue)->item_size);             \
            (queue)->tail = ((queue)->tail + 1) % (queue)->queue_size; \
            (queue)->count++;                                        \
            thread_status = SCHEDULE_ACTIVE;                         \
            Yos_hal_exit_critical(__state);                          \
        }                                                           \
    } while(0)

/**
 * @brief 从队列接收消息（带超时）
 * @param pt protothread指针
 * @param queue 队列指针
 * @param item 接收消息的缓冲区指针
 * @param timeout_ms 超时时间（毫秒）
 * @param result 结果变量（PT_SEM_SUCCESSFUL 或 PT_SEM_TIMEOUT）
 */
#define PT_QUEUE_RECEIVE_TIMEOUT(pt, queue, item, timeout_ms, result) \
    do {                                                              \
        result = PT_SEM_TIMEOUT;                                      \
        PT_WAIT_UNTIL_TIMEOUT(pt, ((queue)->count > 0), timeout_ms, result); \
        if (result == PT_SEM_SUCCESSFUL) {                            \
            uint32_t __state = Yos_hal_enter_critical();               \
            void *__src = (uint8_t *)(queue)->buffer + (queue)->head * (queue)->item_size; \
            memcpy((item), __src, (queue)->item_size);                  \
            (queue)->head = ((queue)->head + 1) % (queue)->queue_size; \
            (queue)->count--;                                           \
            thread_status = SCHEDULE_ACTIVE;                            \
            Yos_hal_exit_critical(__state);                              \
        }                                                              \
    } while(0)

/* ==================== 邮箱宏接口 ==================== */

/**
 * @brief 初始化邮箱
 * @param mailbox 邮箱指针
 * @param msg_buf 消息缓冲区指针
 * @param msg_sz 消息大小（字节）
 */
#define PT_MAILBOX_INIT(mailbox, msg_buf, msg_sz) \
    do {                                              \
        yos_mailbox_t *__mailbox_ptr = (mailbox);     \
        __mailbox_ptr->message = (msg_buf);          \
        __mailbox_ptr->message_size = (msg_sz);      \
        __mailbox_ptr->valid = 0;                     \
    } while(0)

/**
 * @brief 发送消息到邮箱（覆盖旧消息，总是成功）
 * @param pt protothread指针
 * @param mailbox 邮箱指针
 * @param msg 要发送的消息指针
 */
#define PT_MAILBOX_SEND(pt, mailbox, msg)         \
    do {                                               \
        uint32_t __state = Yos_hal_enter_critical();   \
        const void *__msg_src = (msg);             \
        memcpy((mailbox)->message, __msg_src, (mailbox)->message_size); \
        (mailbox)->valid = 1;                           \
        thread_status = SCHEDULE_ACTIVE;                \
        Yos_hal_exit_critical(__state);                  \
    } while(0)

/**
 * @brief 发送消息到邮箱（等待邮箱空）
 * @param pt protothread指针
 * @param mailbox 邮箱指针
 * @param msg 要发送的消息指针
 * @details 在临界区内检查条件，确保原子操作
 */
#define PT_MAILBOX_POST(pt, mailbox, msg)         \
    do {                                               \
        uint32_t __state;                               \
        uint8_t __sent = 0;                            \
        const void *__msg_src = (msg);             \
        PT_WAIT_UNTIL(pt, ({                          \
            __sent = 0;                                 \
            __state = Yos_hal_enter_critical();        \
            if ((mailbox)->valid == 0) {                \
                memcpy((mailbox)->message, __msg_src, (mailbox)->message_size); \
                (mailbox)->valid = 1;                   \
                thread_status = SCHEDULE_ACTIVE;        \
                __sent = 1;                             \
            }                                           \
            Yos_hal_exit_critical(__state);             \
            __sent;                                     \
        }));                                           \
    } while(0)

/**
 * @brief 从邮箱接收消息（阻塞）
 * @param pt protothread指针
 * @param mailbox 邮箱指针
 * @param msg 接收消息的缓冲区指针
 * @details 在临界区内检查条件，确保原子操作
 */
#define PT_MAILBOX_RECEIVE(pt, mailbox, msg)       \
    do {                                                \
        uint32_t __state;                                \
        uint8_t __received = 0;                          \
        void *__msg_dst = (msg);                     \
        PT_WAIT_UNTIL(pt, ({                           \
            __received = 0;                             \
            __state = Yos_hal_enter_critical();          \
            if ((mailbox)->valid == 1) {                  \
                memcpy(__msg_dst, (mailbox)->message, (mailbox)->message_size); \
                (mailbox)->valid = 0;                     \
                thread_status = SCHEDULE_ACTIVE;          \
                __received = 1;                           \
            }                                            \
            Yos_hal_exit_critical(__state);               \
            __received;                                  \
        }));                                            \
    } while(0)

/**
 * @brief 从邮箱接收消息（带超时）
 * @param pt protothread指针
 * @param mailbox 邮箱指针
 * @param msg 接收消息的缓冲区指针
 * @param timeout_ms 超时时间（毫秒）
 * @param result 结果变量（PT_SEM_SUCCESSFUL 或 PT_SEM_TIMEOUT）
 */
#define PT_MAILBOX_RECEIVE_TIMEOUT(pt, mailbox, msg, timeout_ms, result) \
    do {                                                                       \
        result = PT_SEM_TIMEOUT;                                                \
        void *__msg_dst = (msg);                                            \
        PT_WAIT_UNTIL_TIMEOUT(pt, ((mailbox)->valid == 1), timeout_ms, result);      \
        if (result == PT_SEM_SUCCESSFUL) {                                      \
            uint32_t __state = Yos_hal_enter_critical();                        \
            memcpy(__msg_dst, (mailbox)->message, (mailbox)->message_size);     \
            (mailbox)->valid = 0;                                                \
            thread_status = SCHEDULE_ACTIVE;                                      \
            Yos_hal_exit_critical(__state);                                       \
        }                                                                       \
    } while(0)

#endif /* __PT_H__ */

/** @} */
