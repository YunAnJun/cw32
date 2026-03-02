/*
 * nr_micro_shell 移植层头文件 (CW32F030 + Y_OS)
 * 声明 shell_putc、可选 shell_get_ts_ns
 */
#ifndef __NR_MICRO_SHELL_PORT_H
#define __NR_MICRO_SHELL_PORT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 向终端输出一个字符（由 nr_micro_shell_core 调用）
 * @param c 字符
 */
void shell_putc(char c);

#ifdef NR_SHELL_CMD_TIME
/**
 * @brief 获取当前时间戳（纳秒），用于 time 命令
 * @return 纳秒时间戳
 */
uint64_t shell_get_ts_ns(void);
#endif

#ifdef __cplusplus
}
#endif

#endif /* __NR_MICRO_SHELL_PORT_H */
