/**
 * asr_handler.h — ASR-PRO 语音识别处理模块
 *
 * 通过 SoftwareSerial 接收 ASR-PRO 的识别结果，
 * 管理唤醒状态机，解析指令 ID，处理超时退出。
 */

#ifndef ASR_HANDLER_H
#define ASR_HANDLER_H

#include <Arduino.h>
#include <SoftwareSerial.h>
#include "config.h"

// ============================================================
// 状态枚举
// ============================================================

enum AsrState {
    STATE_IDLE,       // 空闲，等待唤醒词
    STATE_ACTIVE,     // 已唤醒，等待床位指令
};

// ============================================================
// 回调函数类型
// ============================================================

// 收到运动指令时的回调（id: 1-4 对应床位号）
typedef void (*OnBedCommand)(uint8_t bedId);

// ============================================================
// 公共接口
// ============================================================

/**
 * 初始化 ASR 串口
 * 创建 SoftwareSerial 实例，设置波特率
 */
void asr_init();

/**
 * 主循环更新函数
 * 轮询串口数据，管理状态机，处理超时
 * 必须在 loop() 中高频调用
 */
void asr_update();

/**
 * 注册"收到床位指令"回调
 * 当识别到床位指令（1-4号）时，回调此函数
 */
void asr_on_command(OnBedCommand callback);

/**
 * 获取当前状态
 */
AsrState asr_get_state();

/**
 * 手动重置状态到 IDLE
 */
void asr_reset();

#endif // ASR_HANDLER_H
