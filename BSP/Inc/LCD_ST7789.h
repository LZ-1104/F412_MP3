#ifndef __LCD_ST7789_H
#define __LCD_ST7789_H

#include "stdint.h"
#include "LCD_Data.h"

#define LCD_WIDTH 240
#define LCD_HEIGHT 320

//颜色定义
#define LCD_COLOR_WHITE 0xFFFF
#define LCD_COLOR_BLACK 0x0000
#define LCD_COLOR_RED 0xF800
#define LCD_COLOR_GREEN 0x07E0
#define LCD_COLOR_BLUE 0x001F
#define LCD_COLOR_YELLOW 0xFFE0
#define LCD_COLOR_CYAN 0x07FF
#define LCD_COLOR_MAGENTA 0xF81F


void LCD_Reset(void);
void LCD_Init(void);
void LCD_Clear(uint16_t color);
void LCD_DrawPixel(uint16_t x, uint16_t y, uint16_t color);
void LCD_DrawPixels(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint16_t* colors);
void LCD_DrawPixels_DMA(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint16_t* colors);
void LCD_ShowImage(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint16_t *img);



#endif /* __LCD_ST7789_H */

