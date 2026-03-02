/**
 * @file shell_uart_task.c
 * @brief 串口终端：UART 中断接收 -> lwrb -> 信号量唤醒 UART 线程 -> 500ms 后读出一帧 -> 邮箱 -> Shell 线程解析并回复
 */
#include "shell_uart_task.h"
#include "main.h"
#include "register_task.h"
#include "task_config.h"
#include "pt.h"
#include "pt_module.h"
#include "nr_micro_shell.h"
#include "lwrb/lwrb.h"
#include "cw32f030_uart.h"
#include "cw32f030.h"
#include "ulog.h"
#include <string.h>
#include <stdio.h>

/* 置 1 开启 UART/Shell 任务调试打印（使用 ulog 格式），方便排查乱码、丢字节等问题。
 * 调试打印会明显增加栈占用，若出现 stack_free=0 / recv len=0 请先改为 0 再测。 */
#define SHELL_UART_DEBUG 1
#ifndef SHELL_UART_DEBUG
#define SHELL_UART_DEBUG  0
#endif
#if SHELL_UART_DEBUG
#define SHELL_UART_DBG(fmt, ...)  ULOG_DEBUG(fmt, ##__VA_ARGS__)
#else
#define SHELL_UART_DBG(fmt, ...)  ((void)0)
#endif

/* 邮箱消息：长度 + 数据（与 NR_SHELL_MAX_LINE_SZ 一致） */
typedef struct {
    uint8_t len;
    char data[NR_SHELL_MAX_LINE_SZ];
} shell_mailbox_msg_t;

#define UART_RX_RING_SIZE  256u

static uint8_t uart_rx_ring[UART_RX_RING_SIZE];
static lwrb_t uart_rx_lwrb;
static yos_sem_t uart_rx_sem;
yos_mailbox_t shell_mailbox;
static shell_mailbox_msg_t shell_mailbox_buf;

/** 1 = 等待本批首字节（收到首字节时 post 信号量）；0 = 本批接收中，仅写 lwrb */
static volatile uint8_t uart_rx_awaiting_first_byte = 1;

static void uart_rx_sem_post_from_isr(void)
{
    uint32_t state = Yos_hal_enter_critical();
    if (uart_rx_sem.count < uart_rx_sem.max_count)
    {
        uart_rx_sem.count++;
        thread_status = SCHEDULE_ACTIVE;
    }
    Yos_hal_exit_critical(state);
}

void shell_uart_init(void)
{
    lwrb_init(&uart_rx_lwrb, uart_rx_ring, UART_RX_RING_SIZE);
    PT_SEM_INIT(&uart_rx_sem, 0, 1);
    PT_MAILBOX_INIT(&shell_mailbox, &shell_mailbox_buf, sizeof(shell_mailbox_buf));
    uart_rx_awaiting_first_byte = 1;

    shell_init();

    USART_ITConfig(DEBUG_USARTx, USART_IT_RC, ENABLE);
    NVIC_SetPriority(UART1_IRQn, 2);
    NVIC_EnableIRQ(UART1_IRQn);
}

void shell_uart_rx_irq_handler(void)
{
    if (USART_GetITStatus(DEBUG_USARTx, USART_IT_RC) != RESET)
    {
        uint8_t b = (uint8_t)USART_ReceiveData_8bit(DEBUG_USARTx);
        USART_ClearITPendingBit(DEBUG_USARTx, USART_IT_RC);
        /* 与任务读取互斥，避免并发破坏读写指针 */
        {
            uint32_t state = Yos_hal_enter_critical();
            lwrb_write(&uart_rx_lwrb, &b, 1);
            Yos_hal_exit_critical(state);
        }
        /* 仅在本批「第一次」收到字节时 post 信号量，后续字节只进 lwrb */
        if (uart_rx_awaiting_first_byte)
        {
            uart_rx_awaiting_first_byte = 0;
            PT_SEM_POST(&uart_rx_sem);
        }
    }
}

static char uart_rx_task(struct pt *pt)
{
    static shell_mailbox_msg_t msg;

    PT_BEGIN(pt);
    for (;;)
    {
        PT_SEM_WAIT(pt, &uart_rx_sem);
        SHELL_UART_DBG("uart_rx: sem wake, wait 500ms");
        PT_WAIT_MS(pt, 500);

        {
            uint32_t state = Yos_hal_enter_critical();
            lwrb_sz_t full = lwrb_get_full(&uart_rx_lwrb);
            if (full > (lwrb_sz_t)NR_SHELL_MAX_LINE_SZ) {
                full = (lwrb_sz_t)NR_SHELL_MAX_LINE_SZ;
            }
            msg.len = (uint8_t)full;
            if (full > 0) {
                lwrb_read(&uart_rx_lwrb, msg.data, full);
            }
            Yos_hal_exit_critical(state);
        }
        SHELL_UART_DBG("uart_rx: read len=%u", (unsigned)msg.len);
        /* 仅在有数据时发送，避免向 shell 发送 len=0（否则会刷 recv len=0）；read len=0 多为 lwrb 被栈溢出破坏 */
        if (msg.len > 0) {
            PT_MAILBOX_SEND(pt, &shell_mailbox, &msg);
            SHELL_UART_DBG("uart_rx: sent mailbox len=%u", (unsigned)msg.len);
        }
        /* 本批处理完毕，恢复为「等待首字节」状态，下一字节将再次 post 信号量 */
        {
            uint32_t state = Yos_hal_enter_critical();
            uart_rx_awaiting_first_byte = 1;
            Yos_hal_exit_critical(state);
        }
    }
    PT_END(pt);
}

static char shell_task(struct pt *pt)
{
    static shell_mailbox_msg_t recv;
    static uint8_t i;

    PT_BEGIN(pt);
    for (;;)
    {
        // SHELL_UART_DBG("mail status=%d", shell_mailbox.valid);
        PT_MAILBOX_RECEIVE(pt, &shell_mailbox, &recv);

#if SHELL_UART_DEBUG
        /* 调试：比较邮箱缓冲区与 recv 本地副本前 7 个字节是否一致，便于排查 mailbox 拷贝问题。
         * 控制为多条短日志，避免单条日志参数过多导致栈占用和 UART 阻塞过久。 */
        {
            unsigned len_recv = recv.len;
            unsigned len_mail = shell_mailbox_buf.len;
            char hex_recv[3u * 7u + 1u];
            char hex_mail[3u * 7u + 1u];
            char *p;
            unsigned u;

            p = hex_recv;
            for (u = 0; u < 7u; u++) {
                p += sprintf(p, "%02x ", (unsigned char)recv.data[u]);
            }
            *p = '\0';

            p = hex_mail;
            for (u = 0; u < 7u; u++) {
                p += sprintf(p, "%02x ", (unsigned char)shell_mailbox_buf.data[u]);
            }
            *p = '\0';

            SHELL_UART_DBG("mailbox len=%u, recv.len=%u", len_mail, len_recv);
            SHELL_UART_DBG("mailbox data first 7 bytes: %s", hex_mail);
            SHELL_UART_DBG("recv    data first 7 bytes: %s", hex_recv);
        }
#endif

        /* 防止被破坏的 len 导致越界或向 shell 灌入过多字符 */
        if (recv.len > NR_SHELL_MAX_LINE_SZ)
            recv.len = NR_SHELL_MAX_LINE_SZ;
        for (i = 0; i < recv.len; i++)
            shell(recv.data[i]);
    }
    PT_END(pt);
}

char uart_rx_pt_task(struct pt *pt) { return uart_rx_task(pt); }
char shell_pt_task(struct pt *pt)   { return shell_task(pt); }
