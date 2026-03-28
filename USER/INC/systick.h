#ifndef _SYSTICK_H
#define _SYSTICK_H

#include "stm32f10x.h"
#include "stm32f10x_conf.h"

void delay_ms(u32 ms);
void delay_us(u32 us);
extern volatile uint32_t g_ms;

#endif
