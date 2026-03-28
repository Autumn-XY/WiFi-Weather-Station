#include "lcd.h"
#include "spi.h"
#include "systick.h"
#include "font.h" 

// 声明函数，确保它们可以被其他文件调用
void LCD_DrawPoint(u16 x, u16 y, u16 color);
void LCD_showch(u16 x1, u16 y1, u16 pin_color, u16 back_color, u8 ch, u8 size);

void LCD_Writ_Bus(u8 dat) 
{	
	LCD_CS_CMD(0);
	SPI2_ReadWriteByte(dat);
	LCD_CS_CMD(1);
}


void LCD_WR_DATA8(u8 dat)
{
	LCD_Writ_Bus(dat);
}

void LCD_WR_DATA(u16 dat)
{
	LCD_Writ_Bus(dat>>8);
	LCD_Writ_Bus(dat);
}


void LCD_WR_REG(u8 dat)
{
	LCD_DC_CMD(0);//迡韜鍔
	LCD_Writ_Bus(dat);
	LCD_DC_CMD(1);//迡杅擂
}


void LCD_Address_Set(u16 x1, u16 y1, u16 x2, u16 y2)
{
	LCD_WR_REG(0x2a);//蹈華硊扢离
	LCD_WR_DATA(x1);
	LCD_WR_DATA(x2);
	LCD_WR_REG(0x2b);//俴華硊扢离
	LCD_WR_DATA(y1);
	LCD_WR_DATA(y2);
	LCD_WR_REG(0x2c);//揣湔ん迡
}


void LCD_Init(void)
{
	SPI2_Init();
	LCD_RES_CMD(0);
	delay_ms(100);
	LCD_RES_CMD(1);
	delay_ms(100);
	
	LCD_BL_CMD(1);
	delay_ms(500);
	if(Chip_Selection==0)  //場宎趙ILI9341
	{
		//************* Start Initial Sequence **********//
		LCD_WR_REG(0x11); //Sleep out 
		delay_ms(120);              //Delay 120ms 
		//************* Start Initial Sequence **********// 
		LCD_WR_REG(0xCF);
		LCD_WR_DATA8(0x00);
		LCD_WR_DATA8(0xC1);
		LCD_WR_DATA8(0X30);
		LCD_WR_REG(0xED);
		LCD_WR_DATA8(0x64);
		LCD_WR_DATA8(0x03);
		LCD_WR_DATA8(0X12);
		LCD_WR_DATA8(0X81);
		LCD_WR_REG(0xE8);
		LCD_WR_DATA8(0x85);
		LCD_WR_DATA8(0x00);
		LCD_WR_DATA8(0x79);
		LCD_WR_REG(0xCB);
		LCD_WR_DATA8(0x39);
		LCD_WR_DATA8(0x2C);
		LCD_WR_DATA8(0x00);
		LCD_WR_DATA8(0x34);
		LCD_WR_DATA8(0x02);
		LCD_WR_REG(0xF7);
		LCD_WR_DATA8(0x20);
		LCD_WR_REG(0xEA);
		LCD_WR_DATA8(0x00);
		LCD_WR_DATA8(0x00);
		LCD_WR_REG(0xC0); //Power control
		LCD_WR_DATA8(0x1D); //VRH[5:0]
		LCD_WR_REG(0xC1); //Power control
		LCD_WR_DATA8(0x12); //SAP[2:0];BT[3:0]
		LCD_WR_REG(0xC5); //VCM control
		LCD_WR_DATA8(0x33);
		LCD_WR_DATA8(0x3F);
		LCD_WR_REG(0xC7); //VCM control
		LCD_WR_DATA8(0x92);
		LCD_WR_REG(0x3A); // Memory Access Control
		LCD_WR_DATA8(0x55);
		LCD_WR_REG(0x36); // Memory Access Control
		if(USE_HORIZONTAL==0)LCD_WR_DATA8(0x08);
		else if(USE_HORIZONTAL==1)LCD_WR_DATA8(0xC8);
		else if(USE_HORIZONTAL==2)LCD_WR_DATA8(0x78);
		else LCD_WR_DATA8(0xA8);
		LCD_WR_REG(0xB1);
		LCD_WR_DATA8(0x00);
		LCD_WR_DATA8(0x12);
		LCD_WR_REG(0xB6); // Display Function Control
		LCD_WR_DATA8(0x0A);
		LCD_WR_DATA8(0xA2);

		LCD_WR_REG(0x44);
		LCD_WR_DATA8(0x02);

		LCD_WR_REG(0xF2); // 3Gamma Function Disable
		LCD_WR_DATA8(0x00);
		LCD_WR_REG(0x26); //Gamma curve selected
		LCD_WR_DATA8(0x01);
		LCD_WR_REG(0xE0); //Set Gamma
		LCD_WR_DATA8(0x0F);
		LCD_WR_DATA8(0x22);
		LCD_WR_DATA8(0x1C);
		LCD_WR_DATA8(0x1B);
		LCD_WR_DATA8(0x08);
		LCD_WR_DATA8(0x0F);
		LCD_WR_DATA8(0x48);
		LCD_WR_DATA8(0xB8);
		LCD_WR_DATA8(0x34);
		LCD_WR_DATA8(0x05);
		LCD_WR_DATA8(0x0C);
		LCD_WR_DATA8(0x09);
		LCD_WR_DATA8(0x0F);
		LCD_WR_DATA8(0x07);
		LCD_WR_DATA8(0x00);
		LCD_WR_REG(0XE1); //Set Gamma
		LCD_WR_DATA8(0x00);
		LCD_WR_DATA8(0x23);
		LCD_WR_DATA8(0x24);
		LCD_WR_DATA8(0x07);
		LCD_WR_DATA8(0x10);
		LCD_WR_DATA8(0x07);
		LCD_WR_DATA8(0x38);
		LCD_WR_DATA8(0x47);
		LCD_WR_DATA8(0x4B);
		LCD_WR_DATA8(0x0A);
		LCD_WR_DATA8(0x13);
		LCD_WR_DATA8(0x06);
		LCD_WR_DATA8(0x30);
		LCD_WR_DATA8(0x38);
		LCD_WR_DATA8(0x0F);
		LCD_WR_REG(0x29); //Display on
	}
	else          //場宎趙ST7789
	{
		LCD_WR_REG(0x11);
		delay_ms(100); //Delay 120ms
		//------------------------------display and color format setting--------------------------------//
		LCD_WR_REG(0X36);// Memory Access Control
		if(USE_HORIZONTAL==0)LCD_WR_DATA8(0x00);
		else if(USE_HORIZONTAL==1)LCD_WR_DATA8(0xC0);
		else if(USE_HORIZONTAL==2)LCD_WR_DATA8(0x70);
		else LCD_WR_DATA8(0xA0);
		LCD_WR_REG(0X3A);
		LCD_WR_DATA8(0X05);
		//--------------------------------ST7789S Frame rate setting-------------------------
		LCD_WR_REG(0xb2);
		LCD_WR_DATA8(0x0c);
		LCD_WR_DATA8(0x0c);
		LCD_WR_DATA8(0x00);
		LCD_WR_DATA8(0x33);
		LCD_WR_DATA8(0x33);
		LCD_WR_REG(0xb7);
		LCD_WR_DATA8(0x35);
		//---------------------------------ST7789S Power setting-----------------------------
		LCD_WR_REG(0xbb);
		LCD_WR_DATA8(0x35);
		LCD_WR_REG(0xc0);
		LCD_WR_DATA8(0x2c);
		LCD_WR_REG(0xc2);
		LCD_WR_DATA8(0x01);
		LCD_WR_REG(0xc3);
		LCD_WR_DATA8(0x13);
		LCD_WR_REG(0xc4);
		LCD_WR_DATA8(0x20);
		LCD_WR_REG(0xc6);
		LCD_WR_DATA8(0x0f);
		LCD_WR_REG(0xca);
		LCD_WR_DATA8(0x0f);
		LCD_WR_REG(0xc8);
		LCD_WR_DATA8(0x08);
		LCD_WR_REG(0x55);
		LCD_WR_DATA8(0x90);
		LCD_WR_REG(0xd0);
		LCD_WR_DATA8(0xa4);
		LCD_WR_DATA8(0xa1);
		//--------------------------------ST7789S gamma setting------------------------------
		LCD_WR_REG(0xe0);
		LCD_WR_DATA8(0xd0);
		LCD_WR_DATA8(0x00);
		LCD_WR_DATA8(0x06);
		LCD_WR_DATA8(0x09);
		LCD_WR_DATA8(0x0b);
		LCD_WR_DATA8(0x2a);
		LCD_WR_DATA8(0x3c);
		LCD_WR_DATA8(0x55);
		LCD_WR_DATA8(0x4b);
		LCD_WR_DATA8(0x08);
		LCD_WR_DATA8(0x16);
		LCD_WR_DATA8(0x14);
		LCD_WR_DATA8(0x19);
		LCD_WR_DATA8(0x20);
		LCD_WR_REG(0xe1);
		LCD_WR_DATA8(0xd0);
		LCD_WR_DATA8(0x00);
		LCD_WR_DATA8(0x06);
		LCD_WR_DATA8(0x09);
		LCD_WR_DATA8(0x0b);
		LCD_WR_DATA8(0x29);
		LCD_WR_DATA8(0x36);
		LCD_WR_DATA8(0x54);
		LCD_WR_DATA8(0x4b);
		LCD_WR_DATA8(0x0d);
		LCD_WR_DATA8(0x16);
		LCD_WR_DATA8(0x14);
		LCD_WR_DATA8(0x21);
		LCD_WR_DATA8(0x20);
		LCD_WR_REG(0x29);
	}
	LCD_Fill(0,0,320,240,BLUE);
}



void LCD_Fill(u16 xsta,u16 ysta,u16 xend,u16 yend,u16 color)
{          
	u16 i,j; 
	LCD_Address_Set(xsta,ysta,xend-1,yend-1);//扢离珆尨毓峓
	for(i=ysta;i<yend;i++)
	{													   	 	
		for(j=xsta;j<xend;j++)
		{
			LCD_WR_DATA(color);
		}
	} 					  	    
}


void LCD_DrawPoint(u16 x,u16 y,u16 color)
{
	LCD_Address_Set(x,y,x,y);//扢离嫖梓弇离 
	LCD_WR_DATA(color);
}

void LCD_ShowImage(uint16_t x, uint16_t y, const uint16_t *img, uint16_t width, uint16_t height) {
    LCD_Address_Set(x, y, x + width - 1, y + height - 1);
    for (uint16_t i = 0; i < height; i++) {
        for (uint16_t j = 0; j < width; j++) {
            LCD_WR_DATA(img[i * width + j]);
        }
    }
}

// 在 lcd.c 中添加以下函数

/**
  * @brief  显示中文字符串（16x16字体）
  * @param  x: 起始X坐标
  * @param  y: 起始Y坐标
  * @param  pin_color: 字体颜色
  * @param  back_color: 背景颜色
  * @param  zw_arr: 中文字符数组
  * @param  num: 字符个数
  * @retval None
  */
void LCD_ShowZWString(u16 x, u16 y, u16 pin_color, u16 back_color, const u8 (*zw_arr)[32], u8 num)
{
    u8 i, j, k;
    u16 x0 = x;
    u32 data;
    
    for(k = 0; k < num; k++)
    {
        // 如果超出屏幕宽度，换行
        if(x > LCD_W - 16)
        {
            x = x0;
            y += 16;
        }
        
        // 显示一个16x16中文字符
        for(i = 0; i < 16; i++)  // 行
        {
            for(j = 0; j < 16; j++)  // 列
            {
                data = zw_arr[k][i*2] << 8 | zw_arr[k][i*2+1];
                if(data & (0x8000 >> j)) // 第j位是1，写字体颜色
                {
                    LCD_DrawPoint(x + j, y + i, pin_color);
                }
                else // 写背景颜色
                {
                    LCD_DrawPoint(x + j, y + i, back_color);
                }
            }
        }
        x += 16; // 下一个字符位置
    }
}

/**
  * @brief  显示英文字符串（16x8字体）
  * @param  x: 起始X坐标
  * @param  y: 起始Y坐标
  * @param  pin_color: 字体颜色
  * @param  back_color: 背景颜色
  * @param  str: 英文字符串
  * @retval None
  */
void LCD_ShowENString(u16 x, u16 y, u16 pin_color, u16 back_color, const char *str)
{
    u16 x0 = x;
    
    while(*str != '\0')
    {
        // 如果超出屏幕宽度，换行
        if(x > LCD_W - 8)
        {
            x = x0;
            y += 16;
        }
        
        LCD_showch(x, y, pin_color, back_color, *str, 16);
        x += 8;
        str++;
    }
}

/**
  * @brief  显示单个成员信息
  * @param  start_x: 起始X坐标
  * @param  start_y: 起始Y坐标
  * @param  name: 姓名中文字符数组
  * @param  name_len: 姓名字符数
  * @param  class_info: 班级信息字符串
  * @param  id: 学号字符串
  * @param  line_spacing: 行间距
  * @retval 返回下一行的Y坐标
  */
u16 LCD_ShowMemberInfo(u16 start_x, u16 start_y, 
                      const u8 (*name)[32], u8 name_len,
                      const char *class_info, 
                      const char *id,
                      u16 line_spacing)
{
    u16 y = start_y;
    
    // 显示姓名
    LCD_ShowZWString(start_x, y, RED, WHITE, name, name_len);
    y += 16 + line_spacing;
    
    // 显示班级信息
    LCD_ShowENString(start_x, y, BLUE, WHITE, class_info);
    y += 16 + line_spacing;
    
    // 显示学号
    LCD_ShowENString(start_x, y, GREEN, WHITE, id);
    y += 16 + line_spacing;
    
    return y;
}
// 在 lcd.c 中添加以下函数

/*******************************************************************
函数名：LCD_showch
函数功能：显示单个字符
函数返回值：void
函数形参：起始行 x1
          起始列 y1
          字体颜色 pin_color
          背景颜色 back_color
          想要显示的字符  ch
          字体大小  size  (16或者24或者32)
          
备注：要想在屏幕上显示一个字，需要去区分两种颜色，一个是背景色  字体颜色
      字符的字体宽度是高度的一般
********************************************************************/
void LCD_showch(u16 x1, u16 y1, u16 pin_color, u16 back_color, u8 ch, u8 size)
{
    u8 i, j;
    u8 sx, num;
    
    // 确保字符在有效范围内
    if(ch < 32 || ch > 126)  // ASCII 可见字符范围
        return;
        
    num = ch - 32;  // 减去空格，得到字库索引
    sx = x1;
    
    if(size == 16)
    {
        for(i = 0; i < 16; i++)
        {
            for(j = 0; j < 8; j++)
            {
                // 检查字库数据是否存在
                if(num < 95)  // ascii_16_8 应该有95个字符（从空格到~）
                {
                    if(ascii_16_8[num][i] & (0x01 << j))  // 第j位是1，写入字体颜色
                    {
                        LCD_DrawPoint(x1, y1, pin_color);
                    }
                    else  // 写入背景颜色
                    {
                        LCD_DrawPoint(x1, y1, back_color);
                    }
                }
                else
                {
                    // 如果字库索引超出范围，画一个默认的点
                    LCD_DrawPoint(x1, y1, back_color);
                }
                x1 += 1;
            }
            y1 += 1;
            x1 = sx;
        }
    }
}



/*******************************************************************
函数名：LCD_showZW
函数功能：显示单个中文
函数返回值：void
函数形参：起始行 x1
          起始列 y1
          字体颜色 pin_color
          背景颜色 back_color
          字符储存的数组  *ch
          字体大小  size  (16或者24或者32)
          
备注：要想在屏幕上显示一个字，需要去区分两种颜色，一个是背景色  字体颜色
      字符的字体宽度是高度的一般
********************************************************************/
void LCD_showZW(u16 x1,u16 y1,u16 pin_color,u16 back_color,u8 *ch,u8 size)
{
    u8 i,j;
    u8 sx;
    u32 data;
    sx=x1;
    if(size==16)
    {
        for(i=0;i<16;i++)  //行
        {
            for(j=0;j<16;j++)  //列
            {
                data=ch[i*2]<<8|ch[i*2+1];
                if(data&0x8000>>j) //ch[i]的第j位是 1  写入字体颜色
                {
                    LCD_DrawPoint(x1,y1,pin_color);  //写入字体颜色
                }
                else   //需要写入的是背景颜色
                {
                    LCD_DrawPoint(x1,y1,back_color);
                }
                x1+=1;
            }
            y1+=1;
            x1=sx;
        }
    }
}

/*******************************************************************
函数名：LCD_ShowString
函数功能：显示字符串
函数返回值：void
函数形参：起始行 x
          起始列 y
          str：显示的字符串
          pin_color：字体颜色
          back_color：背景颜色
          sizey：字体大小（中文未实现大小选择）
          
备注：对于英文字符来说，字段是空格的一半
********************************************************************/
void LCD_ShowString(u16 x, u16 y, u8 *str, u16 pin_color, u16 back_color, u8 sizey)
{
    while(*str != '\0')
    {
        if(*str < 127) //ASCII可见字符最大为126
        {
            LCD_showch(x, y, pin_color, back_color, *str, sizey); //显示字符
            x += sizey/2; //列地址偏移size/2
            str++;
            if(x > 240-sizey/2) //如果走到了边沿
            {
                x = 0; //回到首列
                y += sizey; //行地址偏移size
            }
        }
        // 可以在这里添加中文支持
        else
        {
            str++; // 跳过中文的高字节
        }
    }
}

// 简化版的字符显示函数，不需要依赖外部字库
void LCD_ShowCharSimple(u16 x, u16 y, u16 color, u8 ch)
{
    u8 i, j;
    u8 temp;
    
    // 简单的8x16点阵字库（只包含数字和字母）
    static const u8 simple_font[][16] = {
        // 数字 0-9
        {0x3C,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x3C,0x00}, // 0
        {0x08,0x18,0x28,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x3E,0x00}, // 1
        {0x3C,0x42,0x42,0x40,0x40,0x20,0x10,0x08,0x04,0x02,0x02,0x02,0x02,0x42,0x7E,0x00}, // 2
        {0x3C,0x42,0x42,0x40,0x40,0x20,0x18,0x20,0x40,0x40,0x40,0x42,0x42,0x42,0x3C,0x00}, // 3
        {0x20,0x30,0x30,0x28,0x28,0x24,0x24,0x22,0x22,0x7E,0x20,0x20,0x20,0x20,0x20,0x00}, // 4
        {0x7E,0x02,0x02,0x02,0x02,0x3E,0x42,0x40,0x40,0x40,0x40,0x42,0x42,0x42,0x3C,0x00}, // 5
        {0x3C,0x42,0x42,0x02,0x02,0x02,0x3A,0x46,0x42,0x42,0x42,0x42,0x42,0x44,0x38,0x00}, // 6
        {0x7E,0x42,0x42,0x40,0x20,0x20,0x10,0x10,0x08,0x08,0x04,0x04,0x04,0x04,0x04,0x00}, // 7
        {0x3C,0x42,0x42,0x42,0x42,0x24,0x18,0x24,0x42,0x42,0x42,0x42,0x42,0x42,0x3C,0x00}, // 8
        {0x3C,0x42,0x42,0x42,0x42,0x42,0x42,0x62,0x5C,0x40,0x40,0x40,0x42,0x42,0x3C,0x00}, // 9
        // 字母 A-F（用于显示十六进制）
        {0x18,0x24,0x24,0x42,0x42,0x42,0x42,0x7E,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x00}, // A
        {0x3E,0x42,0x42,0x42,0x42,0x42,0x3E,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x3E,0x00}, // B
        {0x3C,0x42,0x42,0x02,0x02,0x02,0x02,0x02,0x02,0x02,0x02,0x02,0x42,0x42,0x3C,0x00}, // C
        {0x3E,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x42,0x3E,0x00}, // D
        {0x7E,0x02,0x02,0x02,0x02,0x02,0x3E,0x02,0x02,0x02,0x02,0x02,0x02,0x02,0x7E,0x00}, // E
        {0x7E,0x02,0x02,0x02,0x02,0x02,0x3E,0x02,0x02,0x02,0x02,0x02,0x02,0x02,0x02,0x00}, // F
    };
    
    // 确定要显示的字符
    u8 index = 0;
    
    if(ch >= '0' && ch <= '9')
    {
        index = ch - '0';
    }
    else if(ch >= 'A' && ch <= 'F')
    {
        index = 10 + (ch - 'A');
    }
    else if(ch >= 'a' && ch <= 'f')
    {
        index = 10 + (ch - 'a');
    }
    else
    {
        // 如果不是数字或A-F，显示一个点
        LCD_DrawPoint(x, y, color);
        return;
    }
    
    // 显示字符
    for(i = 0; i < 16; i++)
    {
        temp = simple_font[index][i];
        for(j = 0; j < 8; j++)
        {
            if(temp & (0x01 << j))
            {
                LCD_DrawPoint(x + j, y + i, color);
            }
        }
    }
}


/*********************************************************************************************************
* 函 数 名 : LCD_ShowPic
* 功能说明 : 显示图片
* 形    参 : 起始坐标：x1 y1  结束坐标 x2 y2 
             *pic  图像取模地址
* 返 回 值 : 无
* 备    注 : 
*********************************************************************************************************/ 
void LCD_ShowPic(unsigned short x1,unsigned short y1,unsigned short x2,unsigned short y2,u8 *ch)
{
    u32 i;
    LCD_Address_Set(x1,y1,x2,y2);
    for(i=0;i<(x2-x1)*(y2-y1);i++)
    {
        LCD_WR_DATA(ch[i*2]<<8|ch[i*2+1]);
    }
}
