#include "LED.h"

void LED_init(void)
{
    // 打开GPIOA时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    // 设置PA0；PA1；PA8端口的输入输出模式
    GPIOA->CRL |= GPIO_CRL_MODE0;
    GPIOA->CRL &= ~GPIO_CRL_CNF0;

    GPIOA->CRL |= GPIO_CRL_MODE1;
    GPIOA->CRL &= ~GPIO_CRL_CNF1;

    GPIOA->CRH |= GPIO_CRH_MODE8;
    GPIOA->CRH &= ~GPIO_CRH_CNF8;

    // 关闭所有灯
    LED_OffAll();
}

void LED_On(u16 led_colour)
{
    GPIOA->ODR &= ~led_colour;
}

void LED_Off(u16 led_colour)
{
    GPIOA->ODR |= led_colour;
}

void LED_OffAll(void)
{
    u8 i;
    for (i = 0; i < 3; i++)
    {
        LED_Off(LED[i]);
    }
}

void LED_OnAll(void)
{
    u8 i;
    for (i = 0; i < 3; i++)
    {
        LED_On(LED[i]);
    }
}

void LED_Flow(void)
{
    u8 i;
    for (i = 0; i < 3; i++)
    {
        LED_On(LED[i]);
        Delay_500ms();
        LED_Off(LED[i]);
    }
}

void LED_Back(void)
{
    LED_Flow();
    LED_On(LED_BLUE);
    Delay_500ms();
    LED_Off(LED_BLUE);
}

void LED_Blink(u16 led_colour)
{
    LED_On(led_colour);
    Delay_500ms();
    LED_Off(led_colour);
}

void LED_Toggole(u16 led)
{
    if ((GPIOA->IDR & led) == 0)
    {
        LED_Off(led);
    }
    else
    {
        LED_On(led);
    }
}
