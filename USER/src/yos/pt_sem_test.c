/**
 * @file pt_sem_test.c
 * @brief PT_SEM_WAIT 与 PT_SEM_POST 简单测试：一个任务等待信号量，另一个周期 post
 */
#include "register_task.h"
#include "pt_sem_test.h"
#include "task_config.h"
#include <stdio.h>

#if PT_SEM_TEST

static yos_sem_t test_sem;

void pt_sem_test_init(void)
{
    PT_SEM_INIT(&test_sem, 0, 100);
}

static char sem_waiter_task(struct pt *pt)
{
    PT_BEGIN(pt);
    // for (;;)
    // {
        // PT_SEM_POST(&test_sem);
        // PT_SEM_POST(&test_sem);
        PT_SEM_WAIT(pt, &test_sem);
        printf("[pt_sem] waiter: got sem, count=%lu, max_count=%lu\r\n",
            (unsigned long)test_sem.count, (unsigned long)test_sem.max_count);
        /* 等足够长（接近 poster 周期），避免同一次 post 被同任务多轮误判为多次获得，输出更接近 1:1 */
        // PT_WAIT_MS(pt, 1800);
    // }
    PT_END(pt);
}

static char sem_poster_task(struct pt *pt)
{
    PT_BEGIN(pt);
    for (;;)
    {
        PT_WAIT_MS(pt, 10000);
        printf("[pt_sem] poster: post sem\r\n");
        PT_SEM_POST(&test_sem);
    }
    PT_END(pt);
}

char pt_sem_waiter_task(struct pt *pt)  { return sem_waiter_task(pt); }
char pt_sem_poster_task(struct pt *pt) { return sem_poster_task(pt); }

#else /* PT_SEM_TEST == 0 */

void pt_sem_test_init(void)
{
}

static char sem_waiter_task(struct pt *pt)
{
    PT_BEGIN(pt);
    for (;;) { PT_WAIT_MS(pt, 1000); }
    PT_END(pt);
}

static char sem_poster_task(struct pt *pt)
{
    PT_BEGIN(pt);
    for (;;) { PT_WAIT_MS(pt, 1000); }
    PT_END(pt);
}

char pt_sem_waiter_task(struct pt *pt)  { return sem_waiter_task(pt); }
char pt_sem_poster_task(struct pt *pt) { return sem_poster_task(pt); }

#endif /* PT_SEM_TEST */
