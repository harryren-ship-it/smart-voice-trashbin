/**
 * VoiceTrashCan.ino — 智能语音垃圾桶 主程序
 *
 * 功能：
 *   1. 接收 ASR-PRO 发来的语音识别结果（单字节 ID）
 *   2. 管理唤醒状态机（IDLE → ACTIVE → IDLE）
 *   3. 识别到床位指令后，向运动控制主机发送 16 位指令码
 *
 * 作者：语音识别交互模块组
 * 平台：Arduino UNO R3 + ASR-PRO
 */

#include "config.h"
#include "debug_utils.h"
#include "asr_handler.h"
#include "motion_iface.h"

// ============================================================
// 回调函数 — 收到床位指令时被调用
// ============================================================

void on_bed_command(uint8_t bedId) {
    uint16_t cmd;

    // 将床位号映射为运动控制指令码
    switch (bedId) {
        case ASR_ID_BED_1: cmd = CMD_BED_1; break;
        case ASR_ID_BED_2: cmd = CMD_BED_2; break;
        case ASR_ID_BED_3: cmd = CMD_BED_3; break;
        case ASR_ID_BED_4: cmd = CMD_BED_4; break;
        default:
            DEBUG_PRINT(F("[错误] 未知床位 ID: "));
            DEBUG_PRINTLN(bedId);
            return;
    }

    // 发送给运动控制主机
    motion_send_cmd(cmd);
}

// ============================================================
// Arduino 标准入口
// ============================================================

void setup() {
    // 1. 初始化调试串口
    debug_init();
    debug_print_ready();

    // 2. 初始化 ASR-PRO 串口
    asr_init();

    // 3. 初始化运动控制串口
    motion_init();

    // 4. 注册回调：当 ASR 识别到床位指令时，执行 on_bed_command
    asr_on_command(on_bed_command);

    DEBUG_PRINTLN(F("[系统] 初始化完成，等待唤醒词..."));
    DEBUG_PRINTLN();
}

void loop() {
    // 处理 ASR-PRO 串口数据 + 状态机
    asr_update();

    // 预留：处理运动控制主机的反馈数据
    while (motion_available() > 0) {
        int byte = motion_read();
        if (byte >= 0) {
            DEBUG_PRINT(F("[反馈] 运动控制主机返回: 0x"));
            DEBUG_PRINTLN_HEX((uint8_t)byte);
        }
    }
}
