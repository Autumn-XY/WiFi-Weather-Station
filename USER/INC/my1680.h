#ifndef _MY1680_H
#define _MY1680_H

#include "stm32f10x.h"
#include "stm32f10x_conf.h"

void MY1680_UART_Init(void);
void my1680_Init(void);
void MY1680_SendData(u8 *str,u16 len);
void MY1680_Wait(void);
void MY1680_PlaySong(u8 folder,u8 song);
void MY1680U_PlayTemperature(u8 temp);
void MY1680U_PlayHumidity(u8 humidity);

#endif
