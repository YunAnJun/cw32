/**
 * @file ulog_port.h
 * @brief ulog 在 Y_OS 下的移植：底层使用 printf，依赖工程已将 printf 重定向到串口
 */
#ifndef ULOG_PORT_H
#define ULOG_PORT_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 初始化 ulog 并订阅 printf 后端（串口输出）
 * @note 需在 UART 初始化之后调用；底层通过 printf 输出，工程中 printf 已重定向到串口
 */
void ulog_port_init(void);

#ifdef __cplusplus
}
#endif

#endif /* ULOG_PORT_H */
