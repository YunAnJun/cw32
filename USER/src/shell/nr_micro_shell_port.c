/*
 * nr_micro_shell 移植层实现 (CW32F030 + Y_OS)
 * shell_putc 通过调试串口输出
 */
#include "nr_micro_shell_port.h"
#include "main.h"
#include "cw32f030_uart.h"

void shell_putc(char c)
{
    USART_SendData_8bit(DEBUG_USARTx, (uint8_t)c);
    while (USART_GetFlagStatus(DEBUG_USARTx, USART_FLAG_TXE) == RESET)
        ;
}

#ifdef NR_SHELL_CMD_TIME
#include "cw32f030_systick.h"

uint64_t shell_get_ts_ns(void)
{
    /* GetTick() 为毫秒，转换为纳秒 */
    return (uint64_t)GetTick() * 1000000ULL;
}
#endif
