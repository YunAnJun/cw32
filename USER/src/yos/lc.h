/**
 * @file lc.h
 * @brief 本地延续（Local Continuations）实现
 * @details 基于 switch() 语句实现协程式控制流
 * 
 * @author Adam Dunkels <adam@sics.se>
 * @copyright Copyright (c) 2004-2005, Swedish Institute of Computer Science
 * 
 * @note 此实现基于 Simon Tatham 的协程实现：
 *       http://www.chiark.greenend.org.uk/~sgtatham/coroutines.html
 * 
 * @warning 如果 LC_SET() 在另一个 switch() 语句内使用，此实现将无法工作！
 * 
 * @details 本地延续使用 C switch() 语句在函数体内恢复执行。
 *          实现基于 switch() 语句可以直接跳转到控制结构（如 if() 或 while()）
 *          体内的特性。
 */

#ifndef __LC_SWITCH_H__
#define __LC_SWITCH_H__

/** @brief 本地延续类型定义 */
typedef unsigned short lc_t;

/**
 * @brief 初始化本地延续
 * @param s 本地延续变量
 */
#define LC_INIT(s) s = 0;

/**
 * @brief 恢复本地延续执行
 * @param s 本地延续变量
 * @details 使用 switch() 语句跳转到保存的位置
 */
#define LC_RESUME(s) switch(s) { case 0:

/**
 * @brief 设置本地延续保存点
 * @param s 本地延续变量
 * @details 保存当前行号，用于后续恢复执行
 */
#define LC_SET(s) s = __LINE__; case __LINE__:

/**
 * @brief 结束本地延续块
 * @param s 本地延续变量
 */
#define LC_END(s) }

#endif /* __LC_SWITCH_H__ */
