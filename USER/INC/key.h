#ifndef _KEY_H
#define _KEY_H

#include "stm32f10x.h"

#define	KEY1_PRESS			GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0)

void key_Init(void);

#endif
