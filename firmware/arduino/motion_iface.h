/**
 * motion_iface.h — 运动控制接口模块
 *
 * 通过 SoftwareSerial 向运动控制主机发送 16 位指令码。
 * 协议兼容现有 STM32 项目的 USART1_Send() 格式。
 */

#ifndef MOTION_IFACE_H
#define MOTION_IFACE_H

#include <Arduino.h>
#include "config.h"

// ============================================================
// 公共接口
// ============================================================

/**
 * 初始化运动控制串口
 */
void motion_init();

/**
 * 发送 16 位运动控制指令
 * @param cmd  16 位指令码（例如 CMD_BED_1 = 0x0001）
 *
 * 发送格式：高字节在前，低字节在后（Big-Endian）
 * 与 STM32 项目 USART1_Send(uint16_t) 协议一致
 */
void motion_send_cmd(uint16_t cmd);

/**
 * 检查运动控制主机是否有数据返回（预留）
 * @return 可读取的字节数
 */
int motion_available();

/**
 * 读取运动控制主机发来的一个字节（预留）
 * @return 读取到的字节，无数据时返回 -1
 */
int motion_read();

#endif // MOTION_IFACE_H
