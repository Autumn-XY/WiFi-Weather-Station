#ifndef _DHT11_H
#define _DHT11_H

#include "stm32f10x.h"

// 模式枚举（输入/输出）
typedef enum{
    MODE_IN = 0,   // 输入模式
    MODE_OUT = 1   // 输出模式
}DHT11_MODE;

// DHT11引脚定义（PC1）
#define DHT11_PORT        GPIOC
#define DHT11_PIN         GPIO_Pin_1
#define DHT11_RCC_CLK     RCC_APB2Periph_GPIOC

// 电平操作宏（ResetBits是拉低，SetBits是拉高）
#define DHT11_HIGH        GPIO_SetBits(DHT11_PORT, DHT11_PIN)   // 总线拉高
#define DHT11_LOW         GPIO_ResetBits(DHT11_PORT, DHT11_PIN) // 总线拉低
#define DHT11_READ_PIN    GPIO_ReadInputDataBit(DHT11_PORT, DHT11_PIN) // 读取引脚电平

// 温湿度数据结构体（仅保留整数部分，小数参与校验）
typedef struct{
    uint8_t humidity_int;  // 湿度整数
    uint8_t temp_int;      // 温度整数
}DHT11_Data;

// 函数声明
void Change_DHT11_Mode(DHT11_MODE flag); // 引脚模式切换
void dht11_Init(void);                   // DHT11初始化
uint8_t DHT11_Read_Data(DHT11_Data *data); // 读取温湿度数据
void DHT11_Delay_us(uint32_t us);        // 微秒延时（核心）

#endif
