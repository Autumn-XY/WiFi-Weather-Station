#ifndef _SU03T_H
#define _SU03T_H

#include "stdio.h"
#include "stm32f10x.h"

#include "dht11.h"
#include "my1680.h"
#include "led.h"

#define SU03T_FRAME_HEAD1  0xAA  // 帧头1
#define SU03T_FRAME_HEAD2  0x55  // 帧头2
#define SU03T_FRAME_LEN    4

typedef enum
{
    CMD_WAKEUP    = 0x01,  // 唤醒（小智你好）
    CMD_DORMANCY  = 0x02,  // 休眠（休眠模式）
    CMD_WHOAREYOU = 0x03,  // 你是谁
    CMD_CURTIME   = 0x05,  // 当前时间
    CMD_CURWEATHER= 0x06,  // 当前天气
    CMD_CURTEMHUM = 0x07,  // 室内环境（温湿度）
    CMD_BATTERY   = 0x09,  // 电池电量
    CMD_PLAYMUSIC = 0x10,  // 播放音乐
    CMD_STOPMUSIC = 0x11,  // 停止播放
    // 其他指令可按需添加（如开灯、播放音乐）
} SU03T_CmdTypeDef;

typedef struct {
    uint16_t len;                // 已接收数据长度
    uint8_t buff[SU03T_FRAME_LEN];  // 接收缓冲区
    uint8_t flag;                // 接收完成标志位（1表示完成）
} UART4_REC;

extern UART4_REC uart4_rec;

void uart4_Init(void);
void SU03T_ParseFrame(void);
void SU03T_HandleCmd(SU03T_CmdTypeDef cmd);
void UART4_IRQHandler(void);

#endif
