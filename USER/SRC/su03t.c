#include "su03t.h"
#include "adc_bat.h"
#include "usart1.h"
#include "string.h"
#include "systick.h"  // 添加 delay 头文件

// 全局接收结构体（匹配su03t.h声明）
UART4_REC uart4_rec = {0};

// UART4初始化（与SU03T模块通信，波特率必须与模块一致）
void uart4_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4, ENABLE);

    // 配置UART4 TX(PC10)、RX(PC11)
    GPIO_InitTypeDef GPIO_InitStruct;
    // TX:复用推挽输出
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOC, &GPIO_InitStruct);
    // RX:浮空输入
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOC, &GPIO_InitStruct);

    // 配置UART4（波特率9600，必须与SU03T模块的波特率一致）
    USART_InitTypeDef USART_InitStruct;
    USART_InitStruct.USART_BaudRate = 9600;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(UART4, &USART_InitStruct);

    // 使能UART4接收中断（接收SU03T返回的指令码）
    USART_ITConfig(UART4, USART_IT_RXNE, ENABLE);
    USART_Cmd(UART4, ENABLE);

    // 配置NVIC中断（确保中断能被响应）
    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannel = UART4_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);
}

// UART4中断服务函数：接收SU03T返回的4字节指令帧
void UART4_IRQHandler(void)
{
    if(USART_GetITStatus(UART4, USART_IT_RXNE) == SET)
    {
        // 1. 读取SU03T返回的1字节数据，存入接收结构体
        uart4_rec.buff[uart4_rec.len++] = USART_ReceiveData(UART4);
        
        // 2. 接收满4字节后，置位"接收完成"标志
        if(uart4_rec.len >= SU03T_FRAME_LEN)
        {
            uart4_rec.flag = 1;  // 标记：指令帧已接收完成
            uart4_rec.len = 0;   // 重置长度，准备下一次接收
        }

        USART_ClearITPendingBit(UART4, USART_IT_RXNE);
    }
}

// 解析SU03T的指令帧（验证帧头+校验码，确保是有效指令）
void SU03T_ParseFrame(void)
{
    if(uart4_rec.flag != 1) return;  // 未接收完成，直接返回

    // 1. 验证帧头：必须是SU03T的标准帧头（0xAA+0x55）
    if(uart4_rec.buff[0] != SU03T_FRAME_HEAD1 || uart4_rec.buff[1] != SU03T_FRAME_HEAD2)
    {
        printf("语音识别失败：帧头错误\r\n");
        uart4_rec.flag = 0;
        memset(uart4_rec.buff, 0, SU03T_FRAME_LEN);
        return;
    }

    // 2. 验证校验码（SU03T的校验规则：前3字节异或）
    uint8_t checksum = uart4_rec.buff[0] ^ uart4_rec.buff[1] ^ uart4_rec.buff[2];
    if(uart4_rec.buff[3] != checksum)
    {
        printf("语音识别失败：校验码错误\r\n");
        uart4_rec.flag = 0;
        memset(uart4_rec.buff, 0, SU03T_FRAME_LEN);
        return;
    }

    // 3. 语音识别成功！打印返回的指令码
    printf("语音识别成功！指令码：0x%02X\r\n", uart4_rec.buff[2]);

    // 4. 执行指令对应的功能（如播报温湿度、电量）
    SU03T_HandleCmd((SU03T_CmdTypeDef)uart4_rec.buff[2]);

    // 5. 重置标志位，准备下一次语音识别
    uart4_rec.flag = 0;
    memset(uart4_rec.buff, 0, SU03T_FRAME_LEN);
}

// 执行语音指令对应的功能
void SU03T_HandleCmd(SU03T_CmdTypeDef cmd)
{
    DHT11_Data dht_data;
    u16 bat_adc;  // 将变量声明移到 switch 外部
    u8 bat_per;   // 将变量声明移到 switch 外部
    
    switch(cmd)
    {
        case CMD_WAKEUP:    // 语音"小智你好"→唤醒
            printf("语音指令：唤醒设备\r\n");
            MY1680_PlaySong(00, 20);  // 播放"已唤醒"
            break;

        case CMD_CURTEMHUM: // 语音"室内环境"→播报温湿度
            DHT11_Read_Data(&dht_data);
            printf("语音指令：室内温度%d℃，湿度%d%%\r\n", dht_data.temp_int, dht_data.humidity_int);
            MY1680U_PlayTemperature(dht_data.temp_int);  // 播报温度
            delay_ms(100);
            MY1680U_PlayHumidity(dht_data.humidity_int); // 播报湿度
            break;

        case CMD_BATTERY:   // 语音"电池电量"→播报电量
            bat_adc = FilterBatVal();
            bat_per = GetBatPerVal(bat_adc);
            printf("语音指令：电池电量%d%%\r\n", bat_per);
            MY1680_PlaySong(00, 24);  // 播放"当前电量"
            delay_ms(50);
            MY1680_PlaySong(00, bat_per/10);  // 播报十位
            delay_ms(50);
            MY1680_PlaySong(00, bat_per%10);  // 播报个位
            delay_ms(50);
            MY1680_PlaySong(00, 25);  // 播放"%"
            break;

        case CMD_PLAYMUSIC: // 语音"播放音乐"→播放音乐
            printf("语音指令：播放音乐\r\n");
            MY1680_PlaySong(01, 01);  // 播放1号文件夹的1号音乐
            break;
            
        default:
            printf("未知语音指令：0x%02X\r\n", cmd);
            break;
    }
}
