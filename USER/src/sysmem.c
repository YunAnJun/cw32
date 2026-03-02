/******************************************************************************/
/** \file sysmem.c
 **
 ** 系统内存管理函数实现文件
 ** 实现_sbrk函数用于堆内存管理
 **
 ******************************************************************************/
/******************************************************************************/
/* Includes ------------------------------------------------------------------*/
#include <errno.h>
#include <stdint.h>
#include <stddef.h>

/******************************************************************************/
/* Variables -----------------------------------------------------------------*/
/**
 * 指向堆使用的高水位标记的指针
 */
static uint8_t *__sbrk_heap_end = NULL;

/******************************************************************************/
/* Functions -----------------------------------------------------------------*/

/**
 * @brief _sbrk() 为新库堆分配内存，被malloc等C库函数使用
 *
 * @verbatim
 * ############################################################################
 * #  .data  #  .bss  #       newlib heap       #          MSP stack          #
 * #         #        #                         # Reserved by _Min_Stack_Size #
 * ############################################################################
 * ^-- RAM start      ^-- _end                             _estack, RAM end --^
 * @endverbatim
 *
 * 此实现从链接器符号'_end'开始分配
 * 链接器符号'_Min_Stack_Size'为MSP堆栈保留内存
 * 实现将链接器符号'_estack'视为RAM结束
 * 注意：如果MSP堆栈在执行过程中的任何时候增长超过保留大小，请增加'_Min_Stack_Size'
 *
 * @param incr 内存大小
 * @return 指向分配内存的指针
 */
void *_sbrk(ptrdiff_t incr)
{
  extern uint8_t _end; /* 在链接器脚本中定义的符号 */
  extern uint8_t _estack; /* 在链接器脚本中定义的符号 */
  extern uint32_t _Min_Stack_Size; /* 在链接器脚本中定义的符号 */
  const uint32_t stack_limit = (uint32_t)&_estack - _Min_Stack_Size;
  const uint8_t *max_heap = (uint8_t *)stack_limit;
  uint8_t *prev_heap_end;

  /* 在第一次调用时初始化堆结束位置 */
  if (NULL == __sbrk_heap_end)
  {
    __sbrk_heap_end = &_end;
  }

  /* 保护堆，防止增长到保留的MSP堆栈区域 */
  if (__sbrk_heap_end + incr > max_heap)
  {
    errno = ENOMEM;
    return (void *)-1;
  }

  prev_heap_end = __sbrk_heap_end;
  __sbrk_heap_end += incr;

  return (void *)prev_heap_end;
}

/* ==================== 栈溢出检测（canary） ==================== */
#define STACK_CANARY_VALUE  0xDEADBEEFU

/**
 * @brief 用 canary 填充整块栈区（在 main 中 Yos_start 之前调用一次）
 * @note 用于后续 stack_free_bytes() 检测高水位
 */
void stack_fill_canary(void)
{
  extern uint8_t _estack;
  extern uint32_t _Min_Stack_Size;
  uint32_t *p = (uint32_t *)((uintptr_t)&_estack - _Min_Stack_Size);
  uint32_t *end = (uint32_t *)&_estack;
  for (; p < end; p++)
    *p = STACK_CANARY_VALUE;
}

/**
 * @brief 从栈底向上扫描，统计未被覆盖的 canary 字数，估算剩余栈字节数
 * @return 估算的剩余栈空间（字节），若已被破坏则可能偏大
 */
uint32_t stack_free_bytes(void)
{
  extern uint8_t _estack;
  extern uint32_t _Min_Stack_Size;
  uint32_t *bottom = (uint32_t *)((uintptr_t)&_estack - _Min_Stack_Size);
  uint32_t *p = bottom;
  uint32_t *end = (uint32_t *)&_estack;
  while (p < end && *p == STACK_CANARY_VALUE)
    p++;
  return (uint32_t)((uintptr_t)(uint8_t *)p - (uintptr_t)(uint8_t *)bottom);
}

/******************************************************************************/
/* EOF (not truncated) */
/******************************************************************************/


