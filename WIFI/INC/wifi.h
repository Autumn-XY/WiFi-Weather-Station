#ifndef _WIFI_H
#define _WIFI_H

#define WIFI_SSID           "222"
#define WIFI_PWD            "31750000"

#include "usart3.h"
#include "USART1.h"
#include "stm32f10x.h"
#include "systick.h"

void WIFI_Init(void);
uint8_t WIFI_SendAT(char*AT,char*respond);
uint8_t WIFI_Connect_Network(uint8_t*ssid, uint8_t*pwd);
uint8_t WIFI_Connect_Servo(uint8_t*ip, uint8_t*port);

#endif
