/**
 * motion_iface.cpp — 运动控制接口模块（实现）
 */

#include "motion_iface.h"
#include "debug_utils.h"
#include <SoftwareSerial.h>

// ============================================================
// 模块内部变量
// ============================================================

static SoftwareSerial motionSerial(MOTION_RX_PIN, MOTION_TX_PIN);  // RX, TX

// ============================================================
// 公共接口实现
// ============================================================

void motion_init() {
    motionSerial.begin(MOTION_BAUD);
    DEBUG_PRINTLN(F("运动控制串口初始化完成 (D4 TX, D5 RX, 38400)"));
}

void motion_send_cmd(uint16_t cmd) {
    uint8_t hi = (cmd >> 8) & 0xFF;   // 高字节
    uint8_t lo = cmd & 0xFF;          // 低字节

    motionSerial.write(hi);
    motionSerial.write(lo);

    DEBUG_PRINT(F("[发送] 运动指令: 0x"));
    DEBUG_PRINT_HEX(hi);
    DEBUG_PRINT_HEX(lo);
    DEBUG_PRINTLN();
}

int motion_available() {
    return motionSerial.available();
}

int motion_read() {
    if (motionSerial.available() > 0) {
        return motionSerial.read();
    }
    return -1;
}
