#ifndef _SPI_H
#define _SPI_H

#include "stm32f10x.h"

//片选控制
#define LCD_CS_CMD(x)        (x)?(GPIO_SetBits(GPIOC,GPIO_Pin_6)):(GPIO_ResetBits(GPIOC,GPIO_Pin_6))
//数据和命令引脚控制
#define LCD_DC_CMD(x)        (x)?(GPIO_SetBits(GPIOC,GPIO_Pin_7)):(GPIO_ResetBits(GPIOC,GPIO_Pin_7))
//复位引脚控制
#define LCD_RES_CMD(x)    (x)?(GPIO_SetBits(GPIOC,GPIO_Pin_8)):(GPIO_ResetBits(GPIOC,GPIO_Pin_8))
//背光控制
#define LCD_BL_CMD(x)        (x)?(GPIO_SetBits(GPIOB,GPIO_Pin_12)):(GPIO_ResetBits(GPIOB,GPIO_Pin_12))

void SPI2_Init(void);
void SPI2_SetSpeed(uint8_t SPI_BaudRatePrescaler);
uint8_t SPI2_ReadWriteByte(uint8_t TxData);

#endif
