/**
 * asr_handler.cpp — ASR-PRO 语音识别处理模块（实现）
 */

#include "asr_handler.h"
#include "debug_utils.h"

// ============================================================
// 模块内部变量
// ============================================================

static SoftwareSerial asrSerial(ASR_RX_PIN, ASR_TX_PIN);  // RX, TX
static AsrState currentState = STATE_IDLE;
static unsigned long wakeTimestamp = 0;    // 唤醒时刻
static OnBedCommand bedCallback = nullptr; // 回调函数指针

// ============================================================
// 内部函数声明
// ============================================================

static void handle_byte(uint8_t byte);
static void enter_active();
static void enter_idle();

// ============================================================
// 公共接口实现
// ============================================================

void asr_init() {
    asrSerial.begin(ASR_BAUD);
    DEBUG_PRINTLN(F("ASR-PRO 串口初始化完成 (D2 RX, D3 TX, 9600)"));
    currentState = STATE_IDLE;
    wakeTimestamp = 0;
}

void asr_update() {
    // 1. 处理接收数据
    while (asrSerial.available() > 0) {
        uint8_t byte = asrSerial.read();
        handle_byte(byte);
    }

    // 2. 检查超时
    if (currentState == STATE_ACTIVE) {
        if (millis() - wakeTimestamp >= WAKE_TIMEOUT) {
            DEBUG_PRINTLN(F("[超时] 唤醒后 10 秒无指令，退出激活状态"));
            enter_idle();
        }
    }
}

void asr_on_command(OnBedCommand callback) {
    bedCallback = callback;
}

AsrState asr_get_state() {
    return currentState;
}

void asr_reset() {
    enter_idle();
}

// ============================================================
// 内部实现
// ============================================================

/**
 * 处理 ASR-PRO 发来的单个字节
 * 协议：ASR-PRO 在 ASR_CODE 中通过串口发送指令 ID（单字节）
 *       ID=0 表示唤醒词确认
 *       ID=1/2/3/4 表示床位指令
 */
static void handle_byte(uint8_t byte) {
    switch (currentState) {

        case STATE_IDLE:
            if (byte == ASR_ID_WAKEUP) {
                enter_active();
            } else if (byte >= ASR_ID_BED_1 && byte <= ASR_ID_BED_4) {
                // 未唤醒了收到床位指令，忽略
                DEBUG_PRINT(F("[忽略] 未唤醒状态下收到床位指令: "));
                DEBUG_PRINTLN(byte);
            } else {
                DEBUG_PRINT(F("[忽略] 未唤醒状态下收到未知字节: 0x"));
                DEBUG_PRINTLN_HEX(byte);
            }
            break;

        case STATE_ACTIVE:
            if (byte == ASR_ID_WAKEUP) {
                // 已唤醒状态下再次收到唤醒词，重置超时
                DEBUG_PRINTLN(F("[刷新] 重新收到唤醒词，重置计时器"));
                wakeTimestamp = millis();
            } else if (byte >= ASR_ID_BED_1 && byte <= ASR_ID_BED_4) {
                // 收到床位指令
                uint8_t bedId = byte; // 1~4
                DEBUG_PRINT(F("[识别] 收到床位指令: "));
                DEBUG_PRINT(bedId);
                DEBUG_PRINTLN(F(" 号床"));

                if (bedCallback != nullptr) {
                    bedCallback(bedId);
                }

                // 指令执行完毕，回到 IDLE
                enter_idle();
            } else {
                DEBUG_PRINT(F("[忽略] 激活状态下收到未知字节: 0x"));
                DEBUG_PRINTLN_HEX(byte);
            }
            break;
    }
}

static void enter_active() {
    currentState = STATE_ACTIVE;
    wakeTimestamp = millis();
    DEBUG_PRINTLN(F("[状态] IDLE → ACTIVE（已唤醒）"));
}

static void enter_idle() {
    currentState = STATE_IDLE;
    wakeTimestamp = 0;
    DEBUG_PRINTLN(F("[状态] ACTIVE → IDLE（空闲）"));
}
