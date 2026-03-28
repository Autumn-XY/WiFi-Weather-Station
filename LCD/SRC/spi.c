#include "spi.h"

//spi通信串口初始化
//LCD_CS--PC6		LCS_DC--PC7		LCD_RST--PC8		LCD_BL_CTL--PB12		LCD_SCL--PB13		
//我们只用到LCD_SDA--PB15   只需要STM32向LCD发送数据，所以用MOSI（主机输出从机输入）
void SPI2_Init(void)
{
	//打开时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2,ENABLE);
	//配置GPIO
	GPIO_InitTypeDef GPIO_InitStruct;
	//PC6/PC7/PC8/PB12直接是推挽输出			速度为高速
	GPIO_InitStruct.GPIO_Mode		= GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin		= GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8;
	GPIO_InitStruct.GPIO_Speed	= GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Pin		= GPIO_Pin_12;
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	//PB13/PB15使用复用推挽
	GPIO_InitStruct.GPIO_Mode		= GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin		= GPIO_Pin_13 | GPIO_Pin_15;
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	
	LCD_CS_CMD(1);
	//配置SPI
	SPI_InitTypeDef SPI_InitStruct;
	SPI_InitStruct.SPI_BaudRatePrescaler		= SPI_BaudRatePrescaler_2;					//2分频
	SPI_InitStruct.SPI_CPHA									= SPI_CPHA_2Edge;										//第二个边沿采样
	SPI_InitStruct.SPI_CPOL									= SPI_CPOL_High;										//空闲时为高电平
	SPI_InitStruct.SPI_CRCPolynomial				= 7;																//CRC多项式（本次用不到）
	SPI_InitStruct.SPI_DataSize							= SPI_DataSize_8b;									//8位数据帧
	SPI_InitStruct.SPI_Direction						= SPI_Direction_2Lines_FullDuplex;	//全双工
	SPI_InitStruct.SPI_FirstBit							= SPI_FirstBit_MSB;									//高位先行
	SPI_InitStruct.SPI_Mode									= SPI_Mode_Master;									//主机模式
	SPI_InitStruct.SPI_NSS									= SPI_NSS_Soft;											//软件片选
	SPI_Init(SPI2,&SPI_InitStruct);
	//使能SPI
	SPI_Cmd(SPI2,ENABLE);
}

//动态修改SPI2的通信速率
void SPI2_SetSpeed(uint8_t SPI_BaudRatePrescaler)
{
  assert_param(IS_SPI_BAUDRATE_PRESCALER(SPI_BaudRatePrescaler));
	SPI2->CR1&=0XFFC7;
	SPI2->CR1|=SPI_BaudRatePrescaler;
	SPI_Cmd(SPI2,ENABLE); 
}

//SPIx 读写一个字节
//TxData:要写入的字节
//返回值:读取到的字节
uint8_t SPI2_ReadWriteByte(uint8_t TxData)
{		
	uint8_t retry=0;				 	
	while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_TXE) == RESET) 				//检查指定的SPI标志位设置与否:发送缓存空标志位
	{
		retry++;
		if(retry>200)	return 0;
	}			  
	SPI_I2S_SendData(SPI2, TxData);	 																			//通过外设SPIx发送一个数据
	retry=0;
	while (SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_RXNE) == RESET) 			//检查指定的SPI标志位设置与否:接受缓存非空标志位
	{
		retry++;
		if(retry>200)	return 0;
	}	  						    
	return SPI_I2S_ReceiveData(SPI2); 																		//返回通过SPIx最近接收的数据
}
