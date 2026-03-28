#include "usart1.h"
#include "stdio.h"
#include "string.h"

void usart1_Init(void)
{
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_USART1,ENABLE);
		
		//配置GPIO
		GPIO_InitTypeDef GPIO_InitStruct;
	
		GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 配置 USART1 RX (PA10) 为浮空输入
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);
	
		//配置USART1
		USART_InitTypeDef USART_InitStruct;

		USART_InitStruct.USART_BaudRate = 115200;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;

		USART_Init(USART1, &USART_InitStruct);
	  USART_Cmd(USART1, ENABLE); 
}

//串口发送1个字符
void usart1_SendByte(u8 data)
{
    // 等待发送数据寄存器为空（即上一字节已移入移位寄存器）
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) != SET);

    // 发送数据
    USART_SendData(USART1, data);
}

//发送字符串
void usart1_SendStr(u8 *str,u16 len)
{
	for(int i=0;i<len;i++)
	{
		usart1_SendByte(str[i]);
	}
}

//串口接收1个字节
u8 USART1_RecByte(void)
{
		u8 data;
    // 等待接收到数据
    while (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) != SET);

    // 读取接收到的数据并返回
		data = USART_ReceiveData(USART1);
    return data;
}

//发送字符串
void usart1_RecStr(u8 *buff)
{
    u8 data;
    u16 i = 0;
    memset(buff, 0, 100); // 清空接收缓冲区（假设buff长度≥100）
    while(1)
    {
        data = USART1_RecByte();
        if(data == '\n' || data == '\r') // 遇到换行/回车停止接收
        {
            break;
        }
        buff[i++] = data;
        if(i >= 99) break; // 防止缓冲区溢出
    }
    buff[i] = '\0'; // 字符串结束符
}

int fputc(int ch, FILE * Stream)
{
    while(USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
    USART_SendData(USART1, ch);
    return ch;
}
