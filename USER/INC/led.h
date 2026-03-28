#ifndef _LED_H
#define _LED_H

#include "stm32f10x.h"

#define LED1_ON			GPIO_ResetBits(GPIOC,GPIO_Pin_5)	
#define LED1_OFF		GPIO_SetBits(GPIOC,GPIO_Pin_5)
#define LED2_ON			GPIO_ResetBits(GPIOC,GPIO_Pin_4)	
#define LED2_OFF		GPIO_SetBits(GPIOC,GPIO_Pin_4)

void led_Init(void);

#endif
