#include "wifi.h"
#include "stdio.h"
#include "string.h"
#include "systick.h"


#define WIFI_SSID						"222"										//热点名称
#define WIFI_PWD						"31750000"										//热点密码

#define Weather_IP					"api.seniverse.com"
#define Weather_Port				"80"


/*******************************************************************
 * Function  : WIFI初始化
 * Parameter : void
 * Return    : void
 * Comment   :
********************************************************************/
void WIFI_Init(void)
{
	//通过PC9串口拉高输出一个高电平从而使能WiFi模块
	WIFI_ENABLE;
	
	printf("等待WIFI模块就绪...\r\n");
	
	while(1)
	{
		if(USART3_rec.flag)
		{
			USART3_rec.flag=0;
			if(strstr((char*)USART3_rec.buff, "ready") != NULL)
			{
				memset(USART3_rec.buff,0,sizeof(USART3_rec.buff));
				break;
			}
		}
	}
	// 关闭回显
	WIFI_SendAT("ATE0\r\n","OK");
	//1 测试指令：AT（回应 OK)
	WIFI_SendAT("AT\r\n","OK");
	//2 设置WIFI为station模式：AT+CWMODE=1;（回应 OK)
	WIFI_SendAT("AT+CWMODE=1\r\n","OK");
	//3 连接网络：AT+CWJAP="ssid","pwd"(需要单独封装函数使用)（回应 OK)
	WIFI_Connect_Network((uint8_t*)WIFI_SSID, (uint8_t*)WIFI_PWD);
	//4  建立TCP连接：AT+CIPSTART=”TYPE","IP","PORT"（需要单独封装函数使用）（回应 OK)
	WIFI_Connect_Servo((uint8_t*)Weather_IP, (uint8_t*)Weather_Port);
	//5 进入透传模式：AT+CIPMODE=1；（回应 OK)
	WIFI_SendAT("AT+CIPMODE=1\r\n","OK");
	//6 发送数据：AT+CIPSEND （回应 >)
	WIFI_SendAT("AT+CIPSEND\r\n",">");
}

/*******************************************************************
 * Function  : WIFI发送AT指令
 * Parameter : u8*AT，u8*respond
 * Return    : u8
 * Comment   : 1代表成功 0代表失败
********************************************************************/
u8 WIFI_SendAT(char*AT,char*respond)
{
	USART3_rec.flag = 0;
	memset(USART3_rec.buff, 0, sizeof(USART3_rec.buff));
	USART3_rec.len = 0;
	
	USART3_SendString((u8*)AT);
	while(1)
	{
		if(USART3_rec.flag)
		{
			USART3_rec.flag=0;
			//if为真，指令对应的回应接收完成
			if(strstr((char*)USART3_rec.buff,respond)!=NULL)
			{	
			  return 1;	
			}
			else
			{
			  return 0;
			}
		}
	}
}

/*******************************************************************
 * Function   : 连接网络
 * Parameter  : u8*ssid, u8*pwd
 * Return     : u8
 * Comment    : 1成功    0失败
********************************************************************/
u8 WIFI_Connect_Network(u8*ssid, u8*pwd)
{
	char buff[100];
	sprintf(buff,"AT+CWJAP=\"%s\",\"%s\"\r\n",ssid,pwd);
	USART3_SendString((u8*)buff);

	USART3_rec.flag = 0;
	memset(USART3_rec.buff, 0, sizeof(USART3_rec.buff));
	USART3_rec.len = 0;
	
	while(1)
	{
		if(USART3_rec.flag)
		{
			USART3_rec.flag = 0;
			if(strstr((char*)USART3_rec.buff,"OK")!=NULL)
			{
				return 1;    
			}
			else
			{
				return 0;
			}
		}
	}
}

/*******************************************************************
 * Function   : WIFI连接服务器
 * Parameter  : u8*ip, u8*port
 * Return     : u8
 * Comment    : 1成功    0失败
                AT+CIPSTART="TCP","ip",port\r\n
 * 说明       : 标准库版本，替换HAL_UART_Transmit为USART3_SendString，统一变量命名
********************************************************************/
u8 WIFI_Connect_Servo(u8*ip, u8*port)
{
	char buff[200];
	sprintf(buff,"AT+CIPSTART=\"TCP\",\"%s\",%s\r\n",ip,port);
	
	USART3_SendString((u8*)buff);
	
	USART3_rec.flag = 0;
	memset(USART3_rec.buff, 0, sizeof(USART3_rec.buff));
	USART3_rec.len = 0;
	
	while(1)
	{
		if(USART3_rec.flag)
		{
			USART3_rec.flag = 0;
			if(strstr((char*)USART3_rec.buff,"OK")!=NULL)
			{
				return 1;    
			}
			else
			{
				return 0;
			}
		}
	}
}

