
#ifndef _LCD_H
#define _LCD_H

#include "stm32f10x.h"

#define USE_HORIZONTAL 2  //扢离筵そ麼氪旳そ珆尨 0麼1峈旳そ 2麼3峈筵そ
#define Chip_Selection 1   //扢离郋え場宎趙 0峈ILI9341  1峈ST7789

#if USE_HORIZONTAL==0||USE_HORIZONTAL==1
#define LCD_W 240
#define LCD_H 320

#else
#define LCD_W 320
#define LCD_H 240
#endif

// 颜色定义
#define WHITE         0xFFFF
#define BLACK         0x0000  
#define BLUE          0x001F  
#define RED           0xF800
#define GREEN         0x07E0
#define YELLOW        0xFFE0
#define MAGENTA       0xF81F
#define CYAN          0x7FFF
#define GRAY          0X8430

// 类型定义
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

// 函数声明
void LCD_Init(void);
void LCD_Fill(u16 xsta, u16 ysta, u16 xend, u16 yend, u16 color);
void LCD_WR_DATA(u16 dat);
void LCD_Address_Set(u16 x1, u16 y1, u16 x2, u16 y2);
void LCD_DrawPoint(u16 x, u16 y, u16 color);
void LCD_showch(u16 x1, u16 y1, u16 pin_color, u16 back_color, u8 ch, u8 size);
void LCD_showZW(u16 x1, u16 y1, u16 pin_color, u16 back_color, u8 *ch, u8 size);
void LCD_ShowString(u16 x, u16 y, u8 *str, u16 pin_color, u16 back_color, u8 sizey);
void LCD_ShowPic(unsigned short x1,unsigned short y1,unsigned short x2,unsigned short y2,u8 *ch);

// 新增的函数声明（从lcd.c中发现）
void LCD_ShowImage(uint16_t x, uint16_t y, const uint16_t *img, uint16_t width, uint16_t height);
void LCD_ShowZWString(u16 x, u16 y, u16 pin_color, u16 back_color, const u8 (*zw_arr)[32], u8 num);
void LCD_ShowENString(u16 x, u16 y, u16 pin_color, u16 back_color, const char *str);
u16 LCD_ShowMemberInfo(u16 start_x, u16 start_y, 
                      const u8 (*name)[32], u8 name_len,
                      const char *class_info, 
                      const char *id,
                      u16 line_spacing);
void LCD_ShowCharSimple(u16 x, u16 y, u16 color, u8 ch);

#endif

											
											
											