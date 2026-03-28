#ifndef __USART3_H
#define __USART3_H

#include "stm32f10x.h"
#include <stdio.h>
#include <string.h>

#define WIFI_ENABLE       GPIO_SetBits(GPIOC, GPIO_Pin_9)
#define WIFI_DISABLE      GPIO_ResetBits(GPIOC, GPIO_Pin_9)

typedef struct{
	u8 buff[1024];	//用于保存接收到的数据
	u8 len;			//用于保存接收到的数据长度
	u8 flag;		//接收完成标志位
}USART3_REC;

extern USART3_REC USART3_rec;

void usart3_Init(void);
void USART3_SendByte(uint8_t data);
void USART3_SendString(u8 *str);
uint8_t USART3_ReceiveByte(void);
uint8_t USART3_ReceiveString(char *buf);
void USART3_IRQHandler(void);



#endif
