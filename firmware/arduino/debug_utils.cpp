/**
 * debug_utils.cpp — 调试日志工具（实现）
 */

#include "debug_utils.h"

void debug_init() {
    Serial.begin(DEBUG_BAUD);
    // 等待串口就绪（仅对 Leonardo/Micro 必要，UNO 上无副作用）
    while (!Serial) {
        ; // wait
    }
}

void debug_print_ready() {
    DEBUG_PRINTLN(F("========================================"));
    DEBUG_PRINTLN(F("  智能语音垃圾桶 — 语音识别交互模块"));
    DEBUG_PRINTLN(F("  Arduino UNO R3 + ASR-PRO"));
    DEBUG_PRINTLN(F("========================================"));
    DEBUG_PRINTLN();
    DEBUG_PRINTLN(F("配置信息:"));
    DEBUG_PRINTLN(F("  唤醒词: \"智能管家\""));
    DEBUG_PRINTLN(F("  指令词: \"一号\" \"二号\" \"三号\" \"四号\""));
    DEBUG_PRINTLN(F("  ASR 串口: D2(RX) D3(TX) @ 9600"));
    DEBUG_PRINTLN(F("  运动控制: D4(TX) D5(RX) @ 38400"));
    DEBUG_PRINTLN(F("  超时: 10 秒"));
    DEBUG_PRINTLN(F("========================================"));
    DEBUG_PRINTLN();
}
