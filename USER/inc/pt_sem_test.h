/**
 * @file pt_sem_test.h
 * @brief PT_SEM_WAIT / PT_SEM_POST 简单测试用例
 */
#ifndef PT_SEM_TEST_H
#define PT_SEM_TEST_H

#include "pt.h"

#ifdef __cplusplus
extern "C" {
#endif

/** 初始化测试用信号量（在 Yos_start 之前调用） */
void pt_sem_test_init(void);

/** 等待信号量任务（PT_SEM_WAIT） */
char pt_sem_waiter_task(struct pt *pt);

/** 释放信号量任务（PT_SEM_POST） */
char pt_sem_poster_task(struct pt *pt);

#ifdef __cplusplus
}
#endif

#endif /* PT_SEM_TEST_H */
