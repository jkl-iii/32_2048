#ifndef __LCD_H__
#define __LCD_H__
#include "stm32f10x.h"

/* 常见颜色 */
#define WHITE 0xFFFF
#define BLACK 0x0000
#define BLUE 0x001F
#define BRED 0XF81F
#define GRED 0XFFE0
#define GBLUE 0X07FF
#define RED 0xF800
#define MAGENTA 0xF81F
#define GREEN 0x07E0
#define CYAN 0x7FFF
#define YELLOW 0xFFE0
#define BROWN 0XBC40 // 棕色
#define BRRED 0XFC07 // 棕红色
#define GRAY 0X8430  // 灰色
extern uint8_t randx;
extern uint8_t randy;
// 渐变色

void LCD_Init(void);
void LCD_ClearScreen(uint64_t bgcolor);
uint64_t LCD_Color24_16(uint64_t bgcolor);

void LCD_luoxuan(void);
void LCD_SetDisplayARea(uint16_t x, uint16_t y, uint16_t width, uint16_t height);

void LCD_Dispaly_number(uint16_t *Location, uint8_t y);
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t point_size, uint16_t fcolor);
void LCD_Display_ASCII(uint16_t x, uint16_t y, uint8_t ch, uint16_t fcolor, uint16_t bgcolor);
void LCD_Display_ASCIIString(uint16_t x, uint16_t y, uint8_t *chs, uint16_t fcolor, uint16_t bgcolor);
void LCD_Display_start(void);
uint8_t *number_to_string(uint16_t number);
uint16_t string_to_number(uint8_t *str);
void LCD_ffff(uint8_t znumber, uint8_t nnumber);
void LCD_ffff_cl(void);
#endif /* __LCD_H__ */
