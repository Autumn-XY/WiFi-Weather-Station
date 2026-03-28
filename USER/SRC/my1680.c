/*
#include "my1680.h"
#include "systick.h"

//RXD  PC12  UART5_TX          GPIOC/GPIOD--APB2
//TXD  PD2  UART5_RX           UART5--APB1
void MY1680_UART_Init(void)
{
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC|RCC_APB2Periph_GPIOD,ENABLE);
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART5,ENABLE);
		//配置GPIO
		GPIO_InitTypeDef GPIO_InitStruct;
		
		//TX
		GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOC, &GPIO_InitStruct);

    // 配置 USART1 RX (PD2) 为浮空输入
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOD, &GPIO_InitStruct);
	
		//配置UART5
		USART_InitTypeDef USART_InitStruct;

		USART_InitStruct.USART_BaudRate = 9600;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
		
		//使能UART
		USART_Init(UART5, &USART_InitStruct);
    USART_Cmd(UART5, ENABLE);  // 新增：使能UART5（必须！）
}


//BUSY--PB8
void my1680_Init(void)
{
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
		
		//配置GPIO
		GPIO_InitTypeDef GPIO_InitStruct;
	
		GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOB, &GPIO_InitStruct);
	
		//通信串口初始化
		MY1680_UART_Init();
}

void MY1680_SendData(u8 *str,u16 len)
{
		for(int i=0; i<len; i++)
    {
        // 等待发送完成（TC标志位：发送完成）
        while(USART_GetFlagStatus(UART5, USART_FLAG_TC) == RESET);
        // 发送1字节数据
        USART_SendData(UART5, str[i]);
    }
    // 等待最后1字节发送完成
    while(USART_GetFlagStatus(UART5, USART_FLAG_TC) == RESET);
}

void MY1680_Wait(void)
{
	while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_8)==1)
	{
		delay_ms(10);
	}
}

void MY1680_PlaySong(u8 folder,u8 song)
{
	u8 cmd[7];
	cmd[0]=0x7E;
	cmd[1]=0x05;
	cmd[2]=0x42;
	cmd[3]=folder;
	cmd[4]=song;
	cmd[5]=cmd[1]^cmd[2]^cmd[3]^cmd[4];
	cmd[6]=0xEF;
	//发送指令帧
	MY1680_SendData(cmd,7);
	//等待播放完成
	MY1680_Wait();
}

//播报室内温度，室外温度
// 播报室内温度
void MY1680U_PlayTemperature(u8 temp)
{
    // 播放“室内温”
    MY1680_PlaySong(00, 12);  // 文件编号12
    delay_ms(50);
		// 播放“目前是”
    MY1680_PlaySong(00, 22);  // 文件编号22
		delay_ms(50);
    
    if (temp >= 10)
    {
        MY1680_PlaySong(00, temp / 10);  // 十位数字（如14的“1”→编号1）
        delay_ms(50);
				MY1680_PlaySong(00, 10);         // 播放“十”
        delay_ms(50);
				if (temp % 10 != 0)
        {
            MY1680_PlaySong(00, temp % 10);  // 个位数字（如14的“4”→编号4）
						delay_ms(50);
				}
    }
    else
    {
        MY1680_PlaySong(00, temp);  // 个位数（如5→编号5）
				delay_ms(50);
		}
    MY1680_PlaySong(00, 11);  // 播放“℃”
}

// 播报室内湿度
void MY1680U_PlayHumidity(u8 humidity)
{
    // 播放“室内湿”
    MY1680_PlaySong(00, 13);  // 文件编号13
    // 播放“目前是”
    MY1680_PlaySong(00, 22);  // 文件编号22
    // 播放“%”
    MY1680_PlaySong(00, 23);  // 文件编号23
    
    if (humidity >= 10)
    {
        MY1680_PlaySong(00, humidity / 10);  // 十位数字
        MY1680_PlaySong(00, humidity % 10);  // 个位数字
    }
    else
    {
        MY1680_PlaySong(00, humidity);  // 个位数
    }
}
*/





#include "my1680.h"
#include "systick.h"

//RXD  PC12  UART5_TX          GPIOC/GPIOD--APB2
//TXD  PD2  UART5_RX           UART5--APB1
void MY1680_UART_Init(void)
{
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC|RCC_APB2Periph_GPIOD,ENABLE);
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART5,ENABLE);
		//配置GPIO
		GPIO_InitTypeDef GPIO_InitStruct;
		
		//TX
		GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOC, &GPIO_InitStruct);

    // 配置 USART1 RX (PD2) 为浮空输入
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOD, &GPIO_InitStruct);
	
		//配置UART5
		USART_InitTypeDef USART_InitStruct;

		USART_InitStruct.USART_BaudRate = 9600;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
		
		//使能UART
		USART_Init(UART5, &USART_InitStruct);
    USART_Cmd(UART5, ENABLE);  // 新增：使能UART5（必须！）
}


//BUSY--PB8
void my1680_Init(void)
{
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
		
		//配置GPIO
		GPIO_InitTypeDef GPIO_InitStruct;
	
		GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOB, &GPIO_InitStruct);
	
		//通信串口初始化
		MY1680_UART_Init();
}

void MY1680_SendData(u8 *str,u16 len)
{
		for(int i=0; i<len; i++)
    {
        // 等待发送完成（TC标志位：发送完成）
        while(USART_GetFlagStatus(UART5, USART_FLAG_TC) == RESET);
        // 发送1字节数据
        USART_SendData(UART5, str[i]);
    }
    // 等待最后1字节发送完成
    while(USART_GetFlagStatus(UART5, USART_FLAG_TC) == RESET);
}

void MY1680_Wait(void)
{
	while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_8)==1)
	{
		delay_ms(10);
	}
}

void MY1680_PlaySong(u8 folder,u8 song)
{
	u8 cmd[7];
	cmd[0]=0x7E;
	cmd[1]=0x05;
	cmd[2]=0x42;
	cmd[3]=folder;
	cmd[4]=song;
	cmd[5]=cmd[1]^cmd[2]^cmd[3]^cmd[4];
	cmd[6]=0xEF;
	//发送指令帧
	MY1680_SendData(cmd,7);
	//等待播放完成
	MY1680_Wait();
}
/*
//播报室内温度，室外温度
// 播报室内温度
void MY1680U_PlayTemperature(u8 temp)
{
    // 播放“室内温”
    MY1680_PlaySong(00, 12);  // 文件编号12
    delay_ms(50);
		// 播放“目前是”
    MY1680_PlaySong(00, 22);  // 文件编号22
		delay_ms(50);
    
     if (temp >= 10)
    {
        MY1680_PlaySong(00, temp / 10);  // 十位数字（如14的“1”→编号1）
        delay_ms(100);
				MY1680_PlaySong(00, 10);         // 播放“十”
        delay_ms(100);
				if (temp % 10 != 0)
        {
            MY1680_PlaySong(00, temp % 10);  // 个位数字（如14的“4”→编号4）
						delay_ms(50);
				}
    }
    else
    {
        MY1680_PlaySong(00, temp);  // 个位数（如5→编号5）
				delay_ms(50);
		}
    MY1680_PlaySong(00, 11);  // 播放“℃”
}
*/
// 播报室内湿度
void MY1680U_PlayTemperature(u8 temp)
{
    // 播放“室内温度”
    MY1680_PlaySong(00, 12);  // 文件编号12
		delay_ms(1000);
    // 播放“目前是”
    MY1680_PlaySong(00, 22);  // 文件编号22
    delay_ms(1000);
    
    if (temp >= 10)
    {
        MY1680_PlaySong(00, temp / 10);  // 十位数字
				delay_ms(1000);
        MY1680_PlaySong(00, temp % 10);  // 个位数字
    }
    else
    {
        MY1680_PlaySong(00, temp);  // 个位数
    }
}

// 播报室内湿度
void MY1680U_PlayHumidity(u8 humidity)
{
    // 播放“室内湿”
    MY1680_PlaySong(00, 13);  // 文件编号13
		delay_ms(1000);
    // 播放“目前是”
    MY1680_PlaySong(00, 22);  // 文件编号22
		delay_ms(1000);
    // 播放“%”
    MY1680_PlaySong(00, 23);  // 文件编号23
		delay_ms(1000);
    
    if (humidity >= 10)
    {
        MY1680_PlaySong(00, humidity / 10);  // 十位数字
				delay_ms(1000);
        MY1680_PlaySong(00, humidity % 10);  // 个位数字
    }
    else
    {
        MY1680_PlaySong(00, humidity);  // 个位数
    }
}

