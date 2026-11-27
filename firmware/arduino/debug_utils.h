/**
 * debug_utils.h — 调试日志工具
 *
 * 通过硬件 Serial 输出带时间戳的调试信息。
 * 后续联调时可一键关闭所有调试输出（注释 DEBUG_ENABLED 即可）。
 */

#ifndef DEBUG_UTILS_H
#define DEBUG_UTILS_H

#include <Arduino.h>
#include "config.h"

// ============================================================
// 调试开关
// ============================================================

// 注释此行可关闭所有调试输出，节省 Flash 空间
#define DEBUG_ENABLED

// ============================================================
// 调试宏
// ============================================================

#ifdef DEBUG_ENABLED
    #define DEBUG_PRINT(x)          Serial.print(x)
    #define DEBUG_PRINTLN(x)        Serial.println(x)
    #define DEBUG_PRINTF(fmt, ...)  Serial.printf(fmt, ##__VA_ARGS__)
    #define DEBUG_PRINT_HEX(b)      Serial.print(b, HEX)
    #define DEBUG_PRINTLN_HEX(b)    Serial.println(b, HEX)
#else
    #define DEBUG_PRINT(x)          ((void)0)
    #define DEBUG_PRINTLN(x)        ((void)0)
    #define DEBUG_PRINTF(fmt, ...)  ((void)0)
    #define DEBUG_PRINT_HEX(b)      ((void)0)
    #define DEBUG_PRINTLN_HEX(b)    ((void)0)
#endif

// ============================================================
// 公共接口
// ============================================================

/**
 * 初始化调试串口（硬件 Serial）
 */
void debug_init();

/**
 * 打印系统就绪信息
 */
void debug_print_ready();

#endif // DEBUG_UTILS_H
