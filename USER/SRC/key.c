#include "key.h"

void key_Init(void)
{
		//¥Úø™ ±÷”
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
		//≈‰÷√GPIO
		GPIO_InitTypeDef gpio_InitStruct;
		gpio_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		gpio_InitStruct.GPIO_Pin = GPIO_Pin_0;
		gpio_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
	
		GPIO_Init(GPIOA, &gpio_InitStruct);
}
