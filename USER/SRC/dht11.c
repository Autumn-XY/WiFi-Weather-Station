#include "systick.h"
#include "dht11.h"

// 微秒延时函数（适配STM32F103 72MHz主频，8MHz改为8*us）
void DHT11_Delay_us(uint32_t us)
{
	
	uint32_t i;
    // 8MHz主频：1us≈8个空操作；72MHz≈72个，可微调数值
    for (i = 0; i < (8 * us); i++) {
        __NOP(); // 空操作，仅消耗时钟周期
    }
}

// 切换DHT11引脚模式（输入/输出）
void Change_DHT11_Mode(DHT11_MODE flag)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    
    // 使能GPIO时钟
    RCC_APB2PeriphClockCmd(DHT11_RCC_CLK, ENABLE);
    
    if(flag == MODE_OUT){ // 输出模式（推挽输出）
        GPIO_InitStruct.GPIO_Pin = DHT11_PIN;
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_Init(DHT11_PORT, &GPIO_InitStruct);
    }
    else{ // 输入模式（浮空输入）
        GPIO_InitStruct.GPIO_Pin = DHT11_PIN;
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
        GPIO_Init(DHT11_PORT, &GPIO_InitStruct);
    }
}

// DHT11初始化（默认设为输出高电平）
void dht11_Init(void)
{
    // 初始化为输出模式
    Change_DHT11_Mode(MODE_OUT);
    // 总线默认拉高
    DHT11_HIGH;
    // 延时1秒，让DHT11上电稳定
    for(uint32_t i=0; i<1000; i++) DHT11_Delay_us(1000);
}

// 读取DHT11单个比特位
static uint8_t DHT11_Read_Bit(void)
{
    uint8_t bit = 0;
    
    // 等待DHT11拉低总线结束（约50us）
    while(DHT11_READ_PIN == RESET);
    // 延时40us，判断高电平时长
    DHT11_Delay_us(40);
    // 高电平>40us为1，否则为0
    if(DHT11_READ_PIN == SET){
        bit = 1;
        // 等待高电平结束
        while(DHT11_READ_PIN == SET);
    }
    return bit;
}

// 读取DHT11单个字节
static uint8_t DHT11_Read_Byte(void)
{
    uint8_t byte = 0;
    // 从高位到低位读取8位
    for(uint8_t i=0; i<8; i++){
        byte <<= 1;          // 左移1位
        byte |= DHT11_Read_Bit(); // 读取当前位
    }
    return byte;
}

// 读取温湿度数据（返回0成功，1失败）
uint8_t DHT11_Read_Data(DHT11_Data *data)
{
    uint8_t buf[5] = {0}; // 存储40位数据：湿度整+湿度小+温度整+温度小+校验和
    
    // 步骤1：主机发送起始信号（输出模式）
    Change_DHT11_Mode(MODE_OUT);
    DHT11_LOW;               // 拉低总线
    DHT11_Delay_us(20000);   // 拉低≥18ms
    DHT11_HIGH;              // 释放总线
    DHT11_Delay_us(30);      // 延时30us，等待DHT11响应
    
    // 步骤2：切换为输入模式，等待DHT11响应
    Change_DHT11_Mode(MODE_IN);
    if(DHT11_READ_PIN == RESET){ // 检测到DHT11拉低响应
        
        // 等待响应低电平结束（约80us）
        while(DHT11_READ_PIN == RESET);
        // 等待响应高电平结束（约80us）
        while(DHT11_READ_PIN == SET);
        
        // 步骤3：读取40位数据（5字节）
        for(uint8_t i=0; i<5; i++){
            buf[i] = DHT11_Read_Byte();
        }
        
        // 步骤4：校验和验证（必须包含小数部分）
        if((buf[0]+buf[1]+buf[2]+buf[3]) == buf[4]){
            data->humidity_int = buf[0]; // 仅保留湿度整数
            data->temp_int     = buf[2]; // 仅保留温度整数
            
            // 范围校验：过滤无效值（DHT11量程：湿度20~90%RH，温度0~50℃）
            /*if(data->humidity_int > 90 || data->humidity_int < 20 ||
               data->temp_int > 50 || data->temp_int < 0){
                return 1; // 无效值，返回失败
            }*/
            return 0; // 读取成功
        }
			
		}

    
    // 读取失败，复位总线为输出高电平
    Change_DHT11_Mode(MODE_OUT);
    DHT11_HIGH;
    return 1; // 读取失败
}
