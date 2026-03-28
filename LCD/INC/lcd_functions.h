#ifndef _LCD_FUNCTIONS_H
#define _LCD_FUNCTIONS_H

#include "stm32f10x.h"

#ifdef __cplusplus
extern "C" {
#endif

// 声明在 lcd.c 中定义的函数
void LCD_DrawPoint(u16 x, u16 y, u16 color);
void LCD_showch(u16 x1, u16 y1, u16 pin_color, u16 back_color, u8 ch, u8 size);
void LCD_showZW(u16 x1, u16 y1, u16 pin_color, u16 back_color, u8 *ch, u8 size);
void LCD_showchar(u16 x1, u16 y1, u16 pin_color, u16 back_color, u8 *ch, u8 size);
void LCD_ShowString(unsigned short x, unsigned short y, unsigned char *str, 
                    unsigned short pin_color, unsigned short back_color, 
                    unsigned char sizey);

#ifdef __cplusplus
}
#endif

#endif

