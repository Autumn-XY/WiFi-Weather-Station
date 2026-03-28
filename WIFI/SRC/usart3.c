#include "usart3.h"

USART3_REC USART3_rec = {0};

//usart3的初始化函数
//WIFI_RXD--PB10--USART3_TX      WIFI_TXD--PB11--USART3_RX      WIFI_ENABLE--PC9
//                              复用推挽            浮空输入            推挽输出
void usart3_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
  USART_InitTypeDef USART_InitStruct;
	
	//开时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO, ENABLE);
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
	
	//GPIO配置
	// PB10 - USART3_TX 复用推挽输出
  GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10;
  GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;  // 复用推挽
  GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOB, &GPIO_InitStruct);
    
  // PB11 - USART3_RX 浮空输入
  GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;
  GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;  // 浮空输入
  GPIO_Init(GPIOB, &GPIO_InitStruct);
    
  // PC9 - WIFI_ENABLE 推挽输出
  GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
  GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;  // 推挽输出
  GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOC, &GPIO_InitStruct);
	
	//先拉低WiFi引脚为低电平
	WIFI_DISABLE;
	
	//usart3的初始化  波特率--115200
	USART_InitStruct.USART_BaudRate = 115200;                    // 波特率115200
  USART_InitStruct.USART_WordLength = USART_WordLength_8b;     // 8位数据位
  USART_InitStruct.USART_StopBits = USART_StopBits_1;          // 1位停止位
  USART_InitStruct.USART_Parity = USART_Parity_No;             // 无校验位
  USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None; // 无硬件流控
  USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx; // 收发模式
  USART_Init(USART3, &USART_InitStruct);

	//中断配置
	//打开RXNE和IDLE中断标志
	USART_ITConfig(USART3,USART_IT_RXNE,ENABLE);
	USART_ITConfig(USART3,USART_IT_IDLE,ENABLE);
	
	//NVIC分组 及其配置
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_InitStruct;
	NVIC_InitStruct.NVIC_IRQChannel          = USART3_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd       = ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority      = 0;
	NVIC_Init(&NVIC_InitStruct);
	
	//USART使能
	USART_Cmd(USART3,ENABLE);
}

//发送与接收
void USART3_SendByte(uint8_t data)
{
    while(USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET);
    USART_SendData(USART3, data);
}

void USART3_SendString(u8 *str)
{
    while(*str)
    {
        USART3_SendByte(*str++);
    }
}

uint8_t USART3_ReceiveByte(void)
{
    while(USART_GetFlagStatus(USART3, USART_FLAG_RXNE) == RESET);
    return (uint8_t)USART_ReceiveData(USART3);
}

uint8_t USART3_ReceiveString(char *buf)
{
    uint8_t i = 0;
    char ch;
    while(1)
    {
        ch = USART3_ReceiveByte();
        if(ch == '\r' || ch == '\n')
        {
            buf[i] = '\0';
            return i;
        }
        buf[i++] = ch;
    }
}



//中断服务函数
void USART3_IRQHandler(void)
{
    u8 data;
    //处理接收非空中断（RXNE）
    if(USART_GetITStatus(USART3,USART_IT_RXNE) != RESET)
    {
        data=USART_ReceiveData(USART3);
        if(data==0)
        {
            USART3_rec.buff[USART3_rec.len++]=' ';
        }
        else
        {
            USART3_rec.buff[USART3_rec.len++]=data;

        }
        //清除RXNE中断标志
        USART_ClearITPendingBit(USART3, USART_IT_RXNE);
    }
    
    //处理空闲中断（IDLE）
    if(USART_GetITStatus(USART3,USART_IT_IDLE) != RESET)
    {
        (void)USART3->SR;
        (void)USART3->DR;
        
        USART3_rec.buff[USART3_rec.len] = '\0';
        USART3_rec.flag = 1; // 置位接收完成标志
        
        printf("%s\r\n",USART3_rec.buff); 
        
        USART3_rec.len = 0; // 重置长度
    }
}

