#ifndef _USART1_H
#define _USART1_H

#include "stm32f10x.h"
#include "stdio.h"

void usart1_Init(void);
void usart1_SendByte(u8 data);
void usart1_SendStr(u8 *str,u16 len);
u8 USART1_RecByte(void);
void usart1_RecStr(u8 *buff);
int fputc(int ch, FILE * Stream);

#endif
