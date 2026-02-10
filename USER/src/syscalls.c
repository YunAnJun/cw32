/******************************************************************************/
/** \file syscalls.c
 **
 ** 系统调用函数实现文件
 ** 用于支持标准C库函数（如printf）在嵌入式系统中的使用
 **
 ******************************************************************************/
/******************************************************************************/
/* Includes ------------------------------------------------------------------*/
#include <sys/stat.h>
#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include <signal.h>
#include <time.h>
#include <sys/time.h>
#include <sys/times.h>

/******************************************************************************/
/* Variables -----------------------------------------------------------------*/
/* 声明外部函数，这些函数在main.c中实现 */
extern int __io_putchar(int ch) __attribute__((weak));
extern int __io_getchar(void) __attribute__((weak));

char *__env[1] = { 0 };
char **environ = __env;

/******************************************************************************/
/* Functions -----------------------------------------------------------------*/

/**
 * @brief 初始化监控句柄（空实现）
 */
void initialise_monitor_handles()
{
}

/**
 * @brief 获取进程ID
 * @return 进程ID（固定返回1）
 */
int _getpid(void)
{
  return 1;
}

/**
 * @brief 终止进程
 * @param pid 进程ID
 * @param sig 信号
 * @return 错误码
 */
int _kill(int pid, int sig)
{
  (void)pid;
  (void)sig;
  errno = EINVAL;
  return -1;
}

/**
 * @brief 退出程序
 * @param status 退出状态
 */
void _exit (int status)
{
  _kill(status, -1);
  while (1) {}    /* 确保程序挂起 */
}

/**
 * @brief 读取数据
 * @param file 文件描述符
 * @param ptr 数据缓冲区
 * @param len 读取长度
 * @return 实际读取的字节数
 */
__attribute__((weak)) int _read(int file, char *ptr, int len)
{
  (void)file;
  int DataIdx;

  for (DataIdx = 0; DataIdx < len; DataIdx++)
  {
    *ptr++ = __io_getchar();
  }

  return len;
}

/**
 * @brief 写入数据（用于printf等函数）
 * @param file 文件描述符
 * @param ptr 数据缓冲区
 * @param len 写入长度
 * @return 实际写入的字节数
 */
__attribute__((weak)) int _write(int file, char *ptr, int len)
{
  (void)file;
  int DataIdx;

  for (DataIdx = 0; DataIdx < len; DataIdx++)
  {
    __io_putchar(*ptr++);
  }
  return len;
}

/**
 * @brief 关闭文件
 * @param file 文件描述符
 * @return 错误码
 */
int _close(int file)
{
  (void)file;
  return -1;
}

/**
 * @brief 获取文件状态
 * @param file 文件描述符
 * @param st 状态结构体指针
 * @return 0表示成功
 */
int _fstat(int file, struct stat *st)
{
  (void)file;
  st->st_mode = S_IFCHR;
  return 0;
}

/**
 * @brief 检查是否为终端设备
 * @param file 文件描述符
 * @return 1表示是终端设备
 */
int _isatty(int file)
{
  (void)file;
  return 1;
}

/**
 * @brief 文件定位
 * @param file 文件描述符
 * @param ptr 偏移量
 * @param dir 定位方向
 * @return 当前位置
 */
int _lseek(int file, int ptr, int dir)
{
  (void)file;
  (void)ptr;
  (void)dir;
  return 0;
}

/**
 * @brief 打开文件
 * @param path 文件路径
 * @param flags 打开标志
 * @return 文件描述符（总是失败返回-1）
 */
int _open(char *path, int flags, ...)
{
  (void)path;
  (void)flags;
  /* 总是返回失败 */
  return -1;
}

/**
 * @brief 等待子进程
 * @param status 状态指针
 * @return 错误码
 */
int _wait(int *status)
{
  (void)status;
  errno = ECHILD;
  return -1;
}

/**
 * @brief 删除文件
 * @param name 文件名
 * @return 错误码
 */
int _unlink(char *name)
{
  (void)name;
  errno = ENOENT;
  return -1;
}

/**
 * @brief 获取进程时间
 * @param buf 时间结构体指针
 * @return 时钟滴答数
 */
clock_t _times(struct tms *buf)
{
  (void)buf;
  return -1;
}

/**
 * @brief 获取文件状态（stat版本）
 * @param file 文件路径
 * @param st 状态结构体指针
 * @return 0表示成功
 */
int _stat(const char *file, struct stat *st)
{
  (void)file;
  st->st_mode = S_IFCHR;
  return 0;
}

/**
 * @brief 创建硬链接
 * @param old 旧路径
 * @param new 新路径
 * @return 错误码
 */
int _link(char *old, char *new)
{
  (void)old;
  (void)new;
  errno = EMLINK;
  return -1;
}

/**
 * @brief 创建子进程
 * @return 错误码
 */
int _fork(void)
{
  errno = EAGAIN;
  return -1;
}

/**
 * @brief 执行程序
 * @param name 程序名
 * @param argv 参数数组
 * @param env 环境变量数组
 * @return 错误码
 */
int _execve(char *name, char **argv, char **env)
{
  (void)name;
  (void)argv;
  (void)env;
  errno = ENOMEM;
  return -1;
}

/******************************************************************************/
/* EOF (not truncated) */
/******************************************************************************/


