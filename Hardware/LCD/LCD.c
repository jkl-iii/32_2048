#include "LCD.h"
#include "FSMC.h"
#include "Delay.h"
#include "Tim3.h"
#include "lcd_font.h"
#include "stdio.h"
#include "string.h"
#include <stdlib.h>
#define LCD_ROW_SIZE 320
uint32_t const color_2048[] = {
    0x87cefa,
    0x8b7e66,
    0xffd700,
    0x8b658b,
    0x458b74,
    0x5d478b,
    0x8b0000,
    0xF29D1F,
    0x00008b,
    0x0BF549,
    0x0D0D0D,
    0xffe4ce,
};
void Inf_LCD_WriteCmd(uint16_t cmd)
{
    uint16_t *cmd_address = (uint16_t *)(0x6c000000);
    *cmd_address = cmd;
}
void Inf_LCD_WriteData(uint16_t data)
{
    uint16_t *data_address = (uint16_t *)(0x6c000800);
    *data_address = data;
}
void LCD_Config(void)
{
    /* 1. 设置灰阶电压以调整TFT面板的伽马特性， 正校准。一般出厂就设置好了 */
    Inf_LCD_WriteCmd(0xE0);
    Inf_LCD_WriteData(0x00);
    Inf_LCD_WriteData(0x07);
    Inf_LCD_WriteData(0x10);
    Inf_LCD_WriteData(0x09);
    Inf_LCD_WriteData(0x17);
    Inf_LCD_WriteData(0x0B);
    Inf_LCD_WriteData(0x41);
    Inf_LCD_WriteData(0x89);
    Inf_LCD_WriteData(0x4B);
    Inf_LCD_WriteData(0x0A);
    Inf_LCD_WriteData(0x0C);
    Inf_LCD_WriteData(0x0E);
    Inf_LCD_WriteData(0x18);
    Inf_LCD_WriteData(0x1B);
    Inf_LCD_WriteData(0x0F);

    /* 2. 设置灰阶电压以调整TFT面板的伽马特性，负校准 */
    Inf_LCD_WriteCmd(0XE1);
    Inf_LCD_WriteData(0x00);
    Inf_LCD_WriteData(0x17);
    Inf_LCD_WriteData(0x1A);
    Inf_LCD_WriteData(0x04);
    Inf_LCD_WriteData(0x0E);
    Inf_LCD_WriteData(0x06);
    Inf_LCD_WriteData(0x2F);
    Inf_LCD_WriteData(0x45);
    Inf_LCD_WriteData(0x43);
    Inf_LCD_WriteData(0x02);
    Inf_LCD_WriteData(0x0A);
    Inf_LCD_WriteData(0x09);
    Inf_LCD_WriteData(0x32);
    Inf_LCD_WriteData(0x36);
    Inf_LCD_WriteData(0x0F);

    /* 3.  Adjust Control 3 (F7h)  */
    /*LCD_WriteCmd(0XF7);
   Inf_LCD_WriteData(0xA9);
   Inf_LCD_WriteData(0x51);
   Inf_LCD_WriteData(0x2C);
   Inf_LCD_WriteData(0x82);*/
    /* DSI write DCS command, use loose packet RGB 666 */

    /* 4. 电源控制1*/
    Inf_LCD_WriteCmd(0xC0);
    Inf_LCD_WriteData(0x11); /* 正伽马电压 */
    Inf_LCD_WriteData(0x09); /* 负伽马电压 */

    /* 5. 电源控制2 */
    Inf_LCD_WriteCmd(0xC1);
    Inf_LCD_WriteData(0x02);
    Inf_LCD_WriteData(0x03);

    /* 6. VCOM控制 */
    Inf_LCD_WriteCmd(0XC5);
    Inf_LCD_WriteData(0x00);
    Inf_LCD_WriteData(0x0A);
    Inf_LCD_WriteData(0x80);

    /* 7. Frame Rate Control (In Normal Mode/Full Colors) (B1h) */
    Inf_LCD_WriteCmd(0xB1);
    Inf_LCD_WriteData(0xB0);
    Inf_LCD_WriteData(0x11);

    /* 8.  Display Inversion Control (B4h) （正负电压反转，减少电磁干扰）*/
    Inf_LCD_WriteCmd(0xB4);
    Inf_LCD_WriteData(0x02);

    /* 9.  Display Function Control (B6h)  */
    Inf_LCD_WriteCmd(0xB6);
    Inf_LCD_WriteData(0x0A);
    Inf_LCD_WriteData(0xA2);

    /* 10. Entry Mode Set (B7h)  */
    Inf_LCD_WriteCmd(0xB7);
    Inf_LCD_WriteData(0xc6);

    /* 11. HS Lanes Control (BEh) */
    Inf_LCD_WriteCmd(0xBE);
    Inf_LCD_WriteData(0x00);
    Inf_LCD_WriteData(0x04);

    /* 12.  Interface Pixel Format (3Ah) */
    Inf_LCD_WriteCmd(0x3A);
    Inf_LCD_WriteData(0x55); /* 0x55 : 16 bits/pixel  */

    /* 13. Sleep Out (11h) 关闭休眠模式 */
    Inf_LCD_WriteCmd(0x11);

    /* 14. 设置屏幕方向和RGB */
    Inf_LCD_WriteCmd(0x36);
    Inf_LCD_WriteData(0x08);

    SysTick_Delay_ms(120);

    /* 14. display on */
    Inf_LCD_WriteCmd(0x29);
}
void LCD_Reset(void)
{
    // 电平拉低
    GPIOG->ODR &= ~GPIO_ODR_ODR15;
    // 延迟
    SysTick_Delay_ms(5);
    // 电平拉高
    GPIOG->ODR |= GPIO_ODR_ODR15;
    // 延迟
    SysTick_Delay_ms(5);
}
void LCD_BGOn(void)
{
    // 拉高电平 点亮背光
    GPIOB->ODR |= GPIO_ODR_ODR0;
    SysTick_Delay_ms(5);
}
void LCD_Init(void)
{
    // FSMC
    FSMC_LCD_Init();

    // 复位LCD
    LCD_Reset();
    // 打开背光
    LCD_BGOn();
    // 基础配置
    LCD_Config();
}

void LCD_SetDisplayARea(uint16_t x, uint16_t y, uint16_t width, uint16_t height)
{
    // 列
    Inf_LCD_WriteCmd(0x2A);
    Inf_LCD_WriteData(x >> 8);
    Inf_LCD_WriteData(x & 0x00ff);
    Inf_LCD_WriteData((x + width - 1) >> 8);
    Inf_LCD_WriteData((x + width - 1) & 0x00ff);
    // 行（页）
    Inf_LCD_WriteCmd(0x2B);
    Inf_LCD_WriteData(y >> 8);
    Inf_LCD_WriteData(y & 0x00ff);
    Inf_LCD_WriteData((y + height - 1) >> 8);
    Inf_LCD_WriteData((y + height - 1) & 0x00ff);
}
// 清屏
// 给屏幕一个统一的颜色 （背景色）

// 屏幕上显示的内容一般会用其他的颜色表示（前景色）
void LCD_ClearScreen(uint64_t bgcolor)
{
    Inf_LCD_WriteCmd(0x2c); // 显存写入指令
    for (uint32_t i = 0; i < 320 * 480; i++)
    {
        Inf_LCD_WriteData(bgcolor);
    }
}

// 将2的幂次数字转换为字符串
// 返回值：转换后的字符串指针
uint8_t *number_to_string(uint16_t number)
{
    static uint8_t buffer[8]; // 静态缓冲区，足够存储2048等数字
    int i = 0;
    uint16_t temp = number;

    // 特殊情况处理
    if (number == 0)
    {
        buffer[0] = '0';
        buffer[1] = '\0';
        return buffer;
    }

    // 将数字的每一位提取出来（逆序）
    while (temp > 0)
    {
        buffer[i] = (temp % 10) + '0';
        temp /= 10;
        i++;
    }

    // 添加字符串结束符
    buffer[i] = '\0';

    // 反转字符串
    int start = 0;
    int end = i - 1;
    while (start < end)
    {
        uint8_t swap = buffer[start];
        buffer[start] = buffer[end];
        buffer[end] = swap;
        start++;
        end--;
    }

    return buffer;
}

/**
 * 将字符串转换为数字
 * @param str 输入的字符串
 * @return 转换后的数字
 */
uint16_t string_to_number(uint8_t *str)
{
    uint16_t result = 0;

    // 处理空指针情况
    if (str == NULL)
    {
        return 0;
    }

    // 遍历字符串中的每个字符
    while (*str != '\0')
    {
        // 如果不是数字字符，则返回当前结果
        if (*str < '0' || *str > '9')
        {
            break;
        }

        // 将字符转换为数字并累加到结果中
        result = result * 10 + (*str - '0');
        str++;
    }

    return result;
}

void LCD_Dispaly_number(uint16_t *Location, uint8_t y)
{
    uint8_t ll = 0;
    uint8_t x = 0;
    while (x < 4)
    {
        LCD_SetDisplayARea(0 + x * 80, 0 + y * 80, 80, 80);
        Inf_LCD_WriteCmd(0x2c); // 显存写入指令
        for (uint32_t j = 0; j < 80 * 80; j++)
        {
            switch (Location[x])
            {
            case 2:
                Inf_LCD_WriteData(LCD_Color24_16(color_2048[0]));
                ll = 0;
                break;
            case 4:
                Inf_LCD_WriteData(LCD_Color24_16(color_2048[1]));
                ll = 1;
                break;
            case 8:
                Inf_LCD_WriteData(LCD_Color24_16(color_2048[2]));
                ll = 2;
                break;
            case 16:
                Inf_LCD_WriteData(LCD_Color24_16(color_2048[3]));
                ll = 3;
                break;
            case 32:
                Inf_LCD_WriteData(LCD_Color24_16(color_2048[4]));
                ll = 4;
                break;
            case 64:
                Inf_LCD_WriteData(LCD_Color24_16(color_2048[5]));
                ll = 5;
                break;
            case 128:
                Inf_LCD_WriteData(LCD_Color24_16(color_2048[6]));
                ll = 6;
                break;
            case 256:
                Inf_LCD_WriteData(LCD_Color24_16(color_2048[7]));
                ll = 7;
                break;
            case 512:
                Inf_LCD_WriteData(LCD_Color24_16(color_2048[8]));
                ll = 8;
                break;
            case 1024:
                Inf_LCD_WriteData(LCD_Color24_16(color_2048[9]));
                ll = 9;
                break;
            case 2048:
                Inf_LCD_WriteData(LCD_Color24_16(color_2048[10]));
                ll = 10;
                break;
            default:
                Inf_LCD_WriteData(LCD_Color24_16(0xffe4ce));
                ll = 11;
                break;
            }
        }
        if (Location[x] == 0)
        {
        }
        else if (Location[x] == 2048)
        {
            LCD_Display_ASCIIString(0 + x * 80 + 8, 0 + y * 80 + 24, number_to_string(Location[x]), WHITE, LCD_Color24_16(color_2048[ll]));
        }
        else if (Location[x] < 99)
        {
            LCD_Display_ASCIIString(0 + x * 80 + 32, 0 + y * 80 + 24, number_to_string(Location[x]), BLACK, LCD_Color24_16(color_2048[ll]));
        }
        else if (Location[x] < 999)
        {
            LCD_Display_ASCIIString(0 + x * 80 + 16, 0 + y * 80 + 24, number_to_string(Location[x]), BLACK, LCD_Color24_16(color_2048[ll]));
        }
        else if (Location[x] < 9999)
        {
            LCD_Display_ASCIIString(0 + x * 80 + 8, 0 + y * 80 + 24, number_to_string(Location[x]), BLACK, LCD_Color24_16(color_2048[ll]));
        }
        x++;
    }
}
void LCD_Display_start(void)
{
    LCD_SetDisplayARea(0, 0, 320, 320);
    Inf_LCD_WriteCmd(0x2C);
    for (uint32_t i = 0; i < 320*320; i++)
    {
        Inf_LCD_WriteData(LCD_Color24_16(0xffe4ce));
    }

}
void LCD_Display_ASCII(uint16_t x, uint16_t y, uint8_t ch, uint16_t fcolor, uint16_t bgcolor)
{

    // 1. 设定显示区域
    LCD_SetDisplayARea(x, y, 16, 32);

    // 2. 获取字体模型 A
    // char *ascii =  (char *)ascii_3216[33];
    // char c
    // int index
    // '1' => 1
    // 'A' => 65 => 33
    // 'C' => 67 => 35
    char *ascii = (char *)ascii_3216[ch - 32];

    // 0x00, 0xE0, 0x1C, 0xE0, 0x1C
    // 3. 发送模型数据
    Inf_LCD_WriteCmd(0x2C);
    // 发送颜色数据
    for (uint32_t i = 0; i < 64; i++)
    {
        uint8_t asc = ascii[i];
        // asc表示一行数据 8 bit, 每一位的值如果为0，表示背景，如果为1，表示前景
        for (uint8_t i = 0; i < 8; i++)
        {
            // 低位优先
            if ((asc & 0x01) == 1)
            {
                Inf_LCD_WriteData(fcolor);
            }
            else
            {
                Inf_LCD_WriteData(bgcolor);
            }
            asc >>= 1;
        }
    }
}

void LCD_Display_ASCIIString(uint16_t x, uint16_t y, uint8_t *str, uint16_t fcolor, uint16_t bgcolor)
{

    uint16_t startX = x;
    // uint16_t startY = y;

    while (*str)
    {
        if (*str == '\n')
        {
            y += 32;
            x = startX;
        }
        else
        {
            if (x + 16 > 320)
            {
                x = 0;
                y += 32;
            }
            LCD_Display_ASCII(x, y, *str, fcolor, bgcolor);
            x += 16;
        }

        str++;
    }
}

uint64_t LCD_Color24_16(uint64_t bgcolor)
{
    uint32_t r = (bgcolor & 0xff0000) >> 16;
    uint32_t g = (bgcolor & 0x00ff00) >> 8;
    uint32_t b = bgcolor & 0x0000ff;
    r = (r >> 3) & 0x1F;
    g = (g >> 2) & 0x3F;
    b = (b >> 3) & 0x1F;
    return (r << 11) | (g << 5) | b;
}

static uint32_t colorhong[] = {
    0xff0000,
    0xfb0a03,
    0xf71306,
    0xf41d09,
    0xf0270c,
    0xec3010,
    0xe83a13,
    0xe54416,
    0xe14d19,
    0xdd571c,
    0xd9611f,
    0xd66a22,
    0xd27425,
    0xce7e29,
    0xca872c,
    0xc6912f,
    0xc39a32,
    0xbfa435,
    0xbbae38,
    0xb7b73b,
    0xb4c13e,
    0xb0cb41,
    0xacd445,
    0xa8de48,
    0xa5e84b,
    0xa1f14e,
    0x9dfb51,
};
void LCD_luoxuan(void)
{
    int32_t x;
    int32_t y;
    int16_t dx = 4;
    int16_t sj = 1;
    x = 320 / 2 - dx / 2;
    y = 480 / 2 - dx / 2;
    int32_t l = 0;
    int32_t u = 0;
    int32_t r = 0;
    int32_t d = 0;
    uint8_t kkk = 3;
    uint8_t xh = 18;
    LCD_DrawPoint(x, y, dx, colorhong[0]);
    while (kkk > 0)
    {
        if (kkk == 2)
        {
            x = 350;
            y = 46;
            l = 47;
            r = 48;
            u = 48;
            d = 47;
            xh = 25;
        }
        // if (flag == 2)
        // {
        //     flag--;
        //     continue;
        // }
        if (kkk == 1)
        {

            // printf("\nx=%d\ny=%d\nl=%d\nr=%d\nu=%d\nd=%d\n", x, y, l, r, u, d);
            xh = 17;
        }
        kkk--;

        for (int32_t i = 1; i < xh; i++)
        {
            for (l = 0; l <= r; l++) // 控制左走几个
            {
                x = x - dx * 2;
                LCD_DrawPoint(x, y, dx, LCD_Color24_16(colorhong[l]));
                SysTick_Delay_us(sj);
            }
            for (d = 0; d <= u; d++)
            { // 控制向下
                y = y + dx * 2;
                LCD_DrawPoint(x, y, dx, LCD_Color24_16(colorhong[d]));
                SysTick_Delay_us(sj);
            }
            for (r = 0; r <= l; r++)
            {
                x = x + dx * 2;
                LCD_DrawPoint(x, y, dx, LCD_Color24_16(colorhong[r]));
                SysTick_Delay_us(sj);
            }
            for (u = 0; u <= d; u++)
            {
                y = y - dx * 2;
                LCD_DrawPoint(x, y, dx, LCD_Color24_16(colorhong[u]));
                SysTick_Delay_us(sj);
            }
        }
    }
}
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t point_size, uint16_t fcolor)
{
    LCD_SetDisplayARea(x, y, point_size, point_size);
    Inf_LCD_WriteCmd(0x2c); // 显存写入指令
    for (uint32_t i = 0; i < point_size * point_size; i++)
    {
        for (uint32_t j = 0; j < 25; j++)
        {
            Inf_LCD_WriteData(fcolor);
        }
    }
}

void LCD_ffff(uint8_t znumber, uint8_t nnumber)
{

    LCD_Display_ASCIIString(0, 324, "Highest score", BLACK, WHITE);
    LCD_Display_ASCIIString(0, 364, number_to_string(znumber), BLACK, WHITE);
    LCD_Display_ASCIIString(0, 404, "Current score", BLACK, WHITE);
    LCD_Display_ASCIIString(0, 444, number_to_string(nnumber), BLACK, WHITE);
}

void LCD_ffff_cl(void)
{
    LCD_Display_ASCIIString(0, 364, "    ", BLACK, WHITE);
    LCD_Display_ASCIIString(0, 444, "    ", BLACK, WHITE);
}
