/**
 * @file ulog_port.c
 * @brief ulog 在 Y_OS 下的移植：输出后端使用 printf，依赖工程已将 printf 重定向到串口
 */
#include "ulog_port.h"
#include "ulog.h"
#include <stdio.h>

#ifdef ULOG_ENABLED

/** 默认输出格式: [LEVEL] message\r\n，便于串口查看 */
static void ulog_printf_backend(ulog_level_t severity, char *msg)
{
    (void)severity;
    printf("[%s] %s\r\n", ulog_level_name(severity), msg);
}

void ulog_port_init(void)
{
    ulog_init();
    ulog_subscribe(ulog_printf_backend, ULOG_DEBUG_LEVEL);
}

#else

void ulog_port_init(void)
{
    (void)0;
}

#endif /* ULOG_ENABLED */
