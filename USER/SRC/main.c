
#include "main.h"
#include "lcd.h"
#include "usart3.h"
#include "wifi.h"
#include <string.h>

// 温湿度数据全局变量
DHT11_Data dht_data;

// 电池电量全局变量
u16 battery_adc_val = 0;
u8 battery_percent = 0;

// 串口接收缓冲区
#define RX_BUFFER_SIZE 100
u8 usart_rx_buffer[RX_BUFFER_SIZE];
u8 usart_rx_index = 0;
u8 usart_rx_ready = 0;

// 系统状态标志
typedef enum {
    SYS_IDLE = 0,
    SYS_PRINT_TEMP_HUMI,
    SYS_PLAY_TEMP_HUMI,
    SYS_LED_ON,
    SYS_LED_OFF,
    SYS_SHOW_BATTERY,
    SYS_SHOW_IMAGE,
    SYS_SHOW_MEMBER_INFO,
    SYS_CONNECT_WIFI
} SystemState;

SystemState sys_state = SYS_IDLE;

// 汉字点阵数据
const u8 xu_char[] = {
    0x00, 0x80, 0x20, 0x80, 0x10, 0x80, 0x11, 0xFC, 0x01, 0x20, 0x02, 0x20, 0xF0, 0x20, 0x10, 0x20,
    0x13, 0xFE, 0x10, 0x20, 0x10, 0x20, 0x10, 0x20, 0x14, 0x20, 0x18, 0x20, 0x10, 0x20, 0x00, 0x20
};

const u8 xin_char[] = {
    0x08, 0x20, 0x08, 0x20, 0xFF, 0xFE, 0x08, 0x20, 0x08, 0x20, 0x02, 0x00, 0x01, 0x00, 0x00, 0x80,
    0x04, 0x08, 0x24, 0x04, 0x24, 0x02, 0x44, 0x02, 0x84, 0x10, 0x04, 0x10, 0x03, 0xF0, 0x00, 0x00
};

const u8 yu_char[] = {
    0x00, 0x00, 0x47, 0xFC, 0x20, 0x40, 0x20, 0x40, 0x03, 0xF8, 0x00, 0x88, 0xE0, 0x88, 0x27, 0xFE,
    0x20, 0x00, 0x20, 0x00, 0x23, 0xF8, 0x22, 0x08, 0x2A, 0x08, 0x32, 0x08, 0x23, 0xF8, 0x02, 0x08
};

const u8 yin_char[] = {
    0x00, 0x00, 0x00, 0x00, 0x3F, 0xF0, 0x04, 0x10, 0x04, 0x10, 0xFF, 0xFE, 0x04, 0x10, 0x04, 0x10,
    0x3F, 0xF0, 0x04, 0x10, 0x04, 0x00, 0x08, 0x00, 0x08, 0x00, 0x10, 0x00, 0x20, 0x00, 0x40, 0x00
};

const u8 qi_char[] = {
    0x01, 0x08, 0x21, 0x08, 0x17, 0xFE, 0x11, 0x08, 0x81, 0x08, 0x41, 0xF8, 0x49, 0x08, 0x09, 0x08,
    0x11, 0xF8, 0x11, 0x08, 0xE1, 0x08, 0x27, 0xFE, 0x20, 0x00, 0x20, 0x90, 0x21, 0x08, 0x02, 0x04
};

const u8 yue_char[] = {
    0x10, 0x28, 0x10, 0x24, 0x10, 0x20, 0x7D, 0xFC, 0x11, 0x20, 0x11, 0x24, 0xFD, 0x24, 0x11, 0x28,
    0x11, 0x28, 0x51, 0x10, 0x5D, 0x94, 0x51, 0x2C, 0x70, 0x44, 0x50, 0x00, 0x4F, 0xFE, 0x80, 0x00
};

const u8 wu_char[] = {
    0x10, 0x80, 0x10, 0x80, 0x50, 0x80, 0x50, 0xFC, 0x7D, 0x54, 0x52, 0x54, 0x90, 0x54, 0x10, 0x94,
    0x1C, 0x94, 0xF1, 0x24, 0x52, 0x24, 0x10, 0x44, 0x10, 0x44, 0x10, 0x84, 0x11, 0x28, 0x10, 0x10
};

const u8 lian_char[] = {
    0x00, 0x88, 0xFC, 0x48, 0x48, 0x50, 0x48, 0x00, 0x79, 0xFC, 0x48, 0x20, 0x48, 0x20, 0x78, 0x20,
    0x4B, 0xFE, 0x48, 0x20, 0x4C, 0x50, 0x78, 0x50, 0xC8, 0x88, 0x08, 0x88, 0x09, 0x04, 0x0A, 0x02
};

const u8 wang_char[] = {
    0x00, 0x00, 0x7F, 0xFC, 0x40, 0x04, 0x40, 0x04, 0x42, 0x14, 0x52, 0x94, 0x4A, 0x54, 0x44, 0x24,
    0x44, 0x24, 0x4A, 0x54, 0x4A, 0x54, 0x52, 0x94, 0x61, 0x04, 0x40, 0x04, 0x40, 0x14, 0x40, 0x08
};

const u8 ban_char[] = {
    0x00, 0x80, 0x00, 0x80, 0xF8, 0xBE, 0x22, 0x88, 0x22, 0x88, 0x22, 0x88, 0x22, 0x88, 0xFA, 0xBE,
    0x22, 0x88, 0x24, 0x88, 0x20, 0x88, 0x39, 0x08, 0xE1, 0x08, 0x42, 0x3E, 0x04, 0x00, 0x08, 0x00
};

const u8 yi_char[] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

// 功能函数声明
void ProcessUSART1Command(void);
void PrintTemperatureHumidity(void);
void PlayTemperatureHumidity(void);
void ControlLED(u8 state);
void ShowBatteryInfo(void);
void ShowImageOnLCD(void);
void ShowMemberInfoOnLCD(void);
void ConnectWiFiAndPrint(void);
void DisplaySystemMenu(void);

// USART1中断服务函数
void USART1_IRQHandler(void)
{
    if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        u8 data = USART_ReceiveData(USART1);
        
        // 回显接收到的字符（可选）
        USART_SendData(USART1, data);
        
        if(data == '\r' || data == '\n')
        {
            if(usart_rx_index > 0)
            {
                usart_rx_buffer[usart_rx_index] = '\0';
                usart_rx_ready = 1;
                usart_rx_index = 0;
            }
        }
        else if(usart_rx_index < RX_BUFFER_SIZE - 1)
        {
            usart_rx_buffer[usart_rx_index++] = data;
        }
        
        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}

// 修改usart1_Init函数以启用中断
void usart1_Init_With_Interrupt(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_USART1,ENABLE);
    
    //配置GPIO
    GPIO_InitTypeDef GPIO_InitStruct;
    
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 配置 USART1 RX (PA10) 为浮空输入
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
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
    
    // 使能接收中断
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
    
    // 配置NVIC
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    
    USART_Cmd(USART1, ENABLE); 
}

int main(void)
{
    // 系统初始化
    SystemInit();
    
    // 初始化各个模块
    usart1_Init_With_Interrupt();  // 使用带中断的串口初始化
    usart3_Init();      // 串口3用于WiFi
    dht11_Init();       // 温湿度传感器
    my1680_Init();      // 语音模块
    key_Init();         // 按键
    led_Init();         // LED
    adc_bat_Init();     // 电池ADC
    LCD_Init();         // LCD显示
    
    // 清屏
    LCD_Fill(0, 0, LCD_W, LCD_H, WHITE);
    
    // 显示欢迎信息
    LCD_ShowENString(50, 50, BLUE, WHITE, "System Ready!");
    LCD_ShowENString(50, 70, GREEN, WHITE, "Send command via USART1");
    
    printf("\r\n=======================================\r\n");
    printf("    多功能控制系统已启动\r\n");
    printf("=======================================\r\n");
    DisplaySystemMenu();
    
    while(1)
    {
        // 检查是否有命令需要处理
        if(usart_rx_ready)
        {
            usart_rx_ready = 0;
            printf("\r\n收到命令: %s\r\n", usart_rx_buffer);
            
            // 根据命令设置系统状态
            if(strstr((char*)usart_rx_buffer, "print_temp") != NULL)
            {
                sys_state = SYS_PRINT_TEMP_HUMI;
            }
            else if(strstr((char*)usart_rx_buffer, "play_temp") != NULL)
            {
                sys_state = SYS_PLAY_TEMP_HUMI;
            }
            else if(strstr((char*)usart_rx_buffer, "led_on") != NULL)
            {
                sys_state = SYS_LED_ON;
            }
            else if(strstr((char*)usart_rx_buffer, "led_off") != NULL)
            {
                sys_state = SYS_LED_OFF;
            }
            else if(strstr((char*)usart_rx_buffer, "battery") != NULL)
            {
                sys_state = SYS_SHOW_BATTERY;
            }
            else if(strstr((char*)usart_rx_buffer, "show_image") != NULL)
            {
                sys_state = SYS_SHOW_IMAGE;
            }
            else if(strstr((char*)usart_rx_buffer, "show_member") != NULL)
            {
                sys_state = SYS_SHOW_MEMBER_INFO;
            }
            else if(strstr((char*)usart_rx_buffer, "connect_wifi") != NULL)
            {
                sys_state = SYS_CONNECT_WIFI;
            }
            else if(strstr((char*)usart_rx_buffer, "help") != NULL)
            {
                DisplaySystemMenu();
            }
            else
            {
                printf("未知命令! 输入'help'查看可用命令\r\n");
            }
        }
        
        // 执行当前状态对应的功能
        switch(sys_state)
        {
            case SYS_PRINT_TEMP_HUMI:
                PrintTemperatureHumidity();
                sys_state = SYS_IDLE;
                break;
                
            case SYS_PLAY_TEMP_HUMI:
                PlayTemperatureHumidity();
                sys_state = SYS_IDLE;
                break;
                
            case SYS_LED_ON:
                ControlLED(1);
                sys_state = SYS_IDLE;
                break;
                
            case SYS_LED_OFF:
                ControlLED(0);
                sys_state = SYS_IDLE;
                break;
                
            case SYS_SHOW_BATTERY:
                ShowBatteryInfo();
                sys_state = SYS_IDLE;
                break;
                
            case SYS_SHOW_IMAGE:
                ShowImageOnLCD();
                sys_state = SYS_IDLE;
                break;
                
            case SYS_SHOW_MEMBER_INFO:
                ShowMemberInfoOnLCD();
                sys_state = SYS_IDLE;
                break;
                
            case SYS_CONNECT_WIFI:
                ConnectWiFiAndPrint();
                sys_state = SYS_IDLE;
                break;
                
            case SYS_IDLE:
            default:
                // 空闲状态
                break;
        }
        
        // 延时
        delay_ms(10);
    }
}

// 1. 打印温度和湿度的值
void PrintTemperatureHumidity(void)
{
    if(DHT11_Read_Data(&dht_data) == 0)
    {
        printf("\r\n=== 温湿度数据 ===\r\n");
        printf("温度: %d℃\r\n", dht_data.temp_int);
        printf("湿度: %d%%\r\n", dht_data.humidity_int);
        printf("==================\r\n");
        
        // 同时在LCD上显示
        LCD_Fill(50, 100, 250, 140, WHITE);
        char temp_str[50];
        sprintf(temp_str, "Temp: %dC  Humi: %d%%", dht_data.temp_int, dht_data.humidity_int);
        LCD_ShowENString(50, 100, RED, WHITE, temp_str);
    }
    else
    {
        printf("温湿度传感器读取失败!\r\n");
        LCD_Fill(50, 100, 250, 120, WHITE);
        LCD_ShowENString(50, 100, RED, WHITE, "DHT11 Read Failed!");
    }
}

// 2. 播报温度和湿度的值
void PlayTemperatureHumidity(void)
{
    if(DHT11_Read_Data(&dht_data) == 0)
    {
        printf("正在播报温湿度...\r\n");
        
        // 播报温度
        MY1680U_PlayTemperature(dht_data.temp_int);
        delay_ms(1500);
        
        // 播报湿度
        MY1680U_PlayHumidity(dht_data.humidity_int);
        delay_ms(1500);
        
        printf("播报完成!\r\n");
    }
    else
    {
        printf("温湿度传感器读取失败，无法播报!\r\n");
    }
}

/*
// 2. 播报温度和湿度的值（优化版）
void PlayTemperatureHumidity(void)
{
    if(DHT11_Read_Data(&dht_data) == 0)
    {
        printf("正在播报温湿度...\r\n");
        
        // 1. 首先显示在LCD上（可选）
        char temp_str[20], humid_str[20];
        sprintf(temp_str, "Temp:%d'C", dht_data.temp_int);
        sprintf(humid_str, "Humid:%d%%", dht_data.humidity_int);
        
        LCD_Fill(0, 200, 319, 239, WHITE); // 清空底部区域
        LCD_ShowENString(10, 210, BLUE, WHITE, temp_str);
        LCD_ShowENString(150, 210, GREEN, WHITE, humid_str);
        
        // 2. 播报温度 - 检查播放完成标志
        printf("播报温度: %d℃\r\n", dht_data.temp_int);
        MY1680U_PlayTemperature(dht_data.temp_int);
        
        
        // 3. 播报湿度
        printf("播报湿度: %d%%\r\n", dht_data.humidity_int);
        MY1680U_PlayHumidity(dht_data.humidity_int);
        
        
        
        // 4. 可选：播放完成提示音
        printf("播报完成!\r\n");
        
        // 在LCD上显示完成状态
        LCD_ShowENString(10, 230, RED, WHITE, "Playback Complete!");
        delay_ms(500);
        LCD_Fill(10, 230, 200, 239, WHITE); // 清除提示
        
    }
    else
    {
        printf("温湿度传感器读取失败，无法播报!\r\n");
        
        // LCD显示错误信息
        LCD_Fill(0, 200, 319, 239, WHITE);
        LCD_ShowENString(50, 210, RED, WHITE, "DHT11 Read Error!");
        
        // 播放错误提示音（如果有）
        //MY1680U_PlayErrorTone(); // 需要实现此函数
        
        //delay_ms(1000);
        //LCD_Fill(0, 200, 319, 239, WHITE); // 清除错误信息
    }
}
*/
// 3. 开灯关灯
void ControlLED(u8 state)
{
    if(state)
    {
        LED1_ON;
        LED2_ON;
        printf("LED已打开\r\n");
        LCD_Fill(50, 120, 150, 140, WHITE);
        LCD_ShowENString(50, 120, GREEN, WHITE, "LED: ON ");
    }
    else
    {
        LED1_OFF;
        LED2_OFF;
        printf("LED已关闭\r\n");
        LCD_Fill(50, 120, 150, 140, WHITE);
        LCD_ShowENString(50, 120, GRAY, WHITE, "LED: OFF");
    }
}

// 4. 显示电量，打印在串口软件上
void ShowBatteryInfo(void)
{
    battery_adc_val = FilterBatVal();
    battery_percent = GetBatPerVal(battery_adc_val);
    
    printf("\r\n=== 电池信息 ===\r\n");
    printf("ADC原始值: %d\r\n", battery_adc_val);
    printf("电池电量: %d%%\r\n", battery_percent);
    printf("================\r\n");
    
    // 在LCD上显示电量
    char bat_str[50];
    sprintf(bat_str, "Battery: %d%%", battery_percent);
    LCD_Fill(50, 140, 200, 160, WHITE);
    LCD_ShowENString(50, 140, BLUE, WHITE, bat_str);
}


extern const unsigned char gImage_picture[136328];
u8 ch[]={0x00,0x00,0x00,0x10,0x10,0x18,0x28,0x28,0x24,0x3C,0x44,0x42,0x42,0xE7,0x00,0x00,/*"A",0*/};
// 5. LCD显示你自己的图片
void ShowImageOnLCD(void)
{
    printf("显示图片...\r\n");
    
    // 清屏
    LCD_Fill(0, 0, LCD_W, LCD_H, WHITE);
    
    // 显示图片
    LCD_ShowPic(0, 0, 320, 213, (u8 *)gImage_picture);
    
    // 可选：显示文本提示
    LCD_ShowENString(100, 220, RED, WHITE, "IMAGE DISPLAY");
   // LCD_ShowENString(80, 240, BLUE, WHITE, "Picture from gImage_picture");
    
    printf("图片显示完成\r\n");
}

// 6. LCD显示小组成员信息
void ShowMemberInfoOnLCD(void)
{
    printf("显示小组成员信息...\r\n");
    
    // 清屏
    LCD_Fill(0, 0, LCD_W, LCD_H, WHITE);
    
    // 显示标题
    LCD_ShowENString(100, 10, RED, WHITE, "TEAM MEMBERS");
    
    // 显示许芯语信息
    u16 y_pos = 40;
    
    // 显示"许芯语"
    LCD_showZW(30, y_pos, MAGENTA, WHITE, (u8*)xu_char, 16);
    LCD_showZW(46, y_pos, MAGENTA, WHITE, (u8*)xin_char, 16);
    LCD_showZW(62, y_pos, MAGENTA, WHITE, (u8*)yu_char, 16);
    
		// 显示空格
    LCD_showch(78, y_pos, BLACK, WHITE, ' ', 16);
    
    // 显示"23"
    LCD_showch(86, y_pos, BLUE, WHITE, '2', 16);
    LCD_showch(94, y_pos, BLUE, WHITE, '3', 16);
    
    // 显示"物联网"
    LCD_showZW(110, y_pos, BLUE, WHITE, (u8*)wu_char, 16);
    LCD_showZW(126, y_pos, BLUE, WHITE, (u8*)lian_char, 16);
    LCD_showZW(142, y_pos, BLUE, WHITE, (u8*)wang_char, 16);
    
    // 显示"一班"
    LCD_showZW(158, y_pos, BLUE, WHITE, (u8*)yi_char, 16);
    LCD_showZW(174, y_pos, BLUE, WHITE, (u8*)ban_char, 16);
    
    // 显示空格
    LCD_showch(190, y_pos, BLACK, WHITE, ' ', 16);
		
    // 显示学号信息
    LCD_ShowENString(198, y_pos, BLUE, WHITE, "23030930");
    
    // 显示尹淇越信息
    y_pos = 70;
    
    // 显示"尹淇越"
    LCD_showZW(30, y_pos, MAGENTA, WHITE, (u8*)yin_char, 16);
    LCD_showZW(46, y_pos, MAGENTA, WHITE, (u8*)qi_char, 16);
    LCD_showZW(62, y_pos, MAGENTA, WHITE, (u8*)yue_char, 16);
    
		// 显示空格
    LCD_showch(78, y_pos, BLACK, WHITE, ' ', 16);
    
    // 显示"23"
    LCD_showch(86, y_pos, BLUE, WHITE, '2', 16);
    LCD_showch(94, y_pos, BLUE, WHITE, '3', 16);
    
    // 显示"物联网"
    LCD_showZW(110, y_pos, BLUE, WHITE, (u8*)wu_char, 16);
    LCD_showZW(126, y_pos, BLUE, WHITE, (u8*)lian_char, 16);
    LCD_showZW(142, y_pos, BLUE, WHITE, (u8*)wang_char, 16);
    
    // 显示"一班"
    LCD_showZW(158, y_pos, BLUE, WHITE, (u8*)yi_char, 16);
    LCD_showZW(174, y_pos, BLUE, WHITE, (u8*)ban_char, 16);
    
    // 显示空格
    LCD_showch(190, y_pos, BLACK, WHITE, ' ', 16);
		
    // 显示学号信息
    LCD_ShowENString(198, y_pos, BLUE, WHITE, "23030931");
    
    printf("小组成员信息显示完成\r\n");
}


// 7. 连接WiFi，串口打印WIFI connected和WiFi GOT IP
void ConnectWiFiAndPrint(void)
{		WIFI_Init();
 /*   printf("\r\n开始连接WiFi...\r\n");
    printf("请确保:\r\n");
    printf("1. WiFi模块已正确连接到USART3\r\n");
    printf("2. WiFi热点可用且密码正确\r\n");
    printf("3. USART3波特率为115200\r\n");
    
    // 在LCD上显示连接状态
    LCD_Fill(0, 160, LCD_W, 200, WHITE);
    LCD_ShowENString(50, 160, YELLOW, WHITE, "Connecting WiFi...");
    
    // 初始化WiFi模块
    WIFI_Init();
    
    // 检查WiFi连接状态
    printf("\r\n查询WiFi连接状态...\r\n");
    LCD_ShowENString(50, 180, YELLOW, WHITE, "Checking status...");
    
    // 发送AT+CWJAP?查询连接状态
    USART3_rec.flag = 0;
    memset(USART3_rec.buff, 0, sizeof(USART3_rec.buff));
    USART3_rec.len = 0;
    
    USART3_SendString((u8*)"AT+CWJAP?\r\n");
    
    u32 timeout = 0;
    while(1)
    {
        if(USART3_rec.flag)
        {
            USART3_rec.flag = 0;
            printf("连接状态响应: %s\r\n", USART3_rec.buff);
            
            if(strstr((char*)USART3_rec.buff, "+CWJAP:") != NULL)
            {
                printf("WIFI CONNECTED\r\n");
                printf("WiFi GOT IP\r\n");
                printf("WiFi连接成功!\r\n");
                
                LCD_Fill(50, 160, 250, 200, WHITE);
                LCD_ShowENString(50, 160, GREEN, WHITE, "WiFi: CONNECTED");
                LCD_ShowENString(50, 180, GREEN, WHITE, "IP GOT");
                break;
            }
            else
            {
                printf("WiFi未连接或连接失败\r\n");
                
                LCD_Fill(50, 160, 250, 200, WHITE);
                LCD_ShowENString(50, 160, RED, WHITE, "WiFi: FAILED");
                LCD_ShowENString(50, 180, RED, WHITE, "Check connection");
                break;
            }
        }
        
        timeout++;
        if(timeout > 5000)  // 5秒超时
        {
            printf("查询连接状态超时!\r\n");
            
            LCD_Fill(50, 160, 250, 200, WHITE);
            LCD_ShowENString(50, 160, RED, WHITE, "WiFi: TIMEOUT");
            break;
        }
        delay_ms(1);
    }
    
    // 查询IP地址
    printf("\r\n查询IP地址...\r\n");
    USART3_rec.flag = 0;
    memset(USART3_rec.buff, 0, sizeof(USART3_rec.buff));
    USART3_rec.len = 0;
    
    USART3_SendString((u8*)"AT+CIFSR\r\n");
    
    timeout = 0;
    while(1)
    {
        if(USART3_rec.flag)
        {
            USART3_rec.flag = 0;
            printf("IP地址: %s\r\n", USART3_rec.buff);
            break;
        }
        
        timeout++;
        if(timeout > 3000)
        {
            printf("查询IP超时\r\n");
            break;
        }
        delay_ms(1);
    }
    
    printf("\r\nWiFi连接过程完成\r\n");
		
		*/
}

// 显示系统菜单
void DisplaySystemMenu(void)
{
    printf("\r\n========== 系统命令菜单 ==========\r\n");
    printf("1. print_temp    - 打印温湿度\r\n");
    printf("2. play_temp     - 播报温湿度\r\n");
    printf("3. led_on        - 打开LED灯\r\n");
    printf("4. led_off       - 关闭LED灯\r\n");
    printf("5. battery       - 显示电池电量\r\n");
    printf("6. show_image    - LCD显示图片\r\n");
    printf("7. show_member   - LCD显示成员信息\r\n");
    printf("8. connect_wifi  - 连接WiFi\r\n");
    printf("9. help          - 显示帮助菜单\r\n");
    printf("===================================\r\n");
    printf("请通过串口发送命令...\r\n");
}

