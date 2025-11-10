#ifndef __LED_H__
#define __LED_H__
#include "stm32f10x.h"
#include "Delay.h"

#define LED_YELLOW GPIO_ODR_ODR0
#define LED_BLUE GPIO_ODR_ODR1
#define LED_GREEN GPIO_ODR_ODR8
#define LED_num 3

static u16 LED[]={LED_YELLOW,LED_BLUE,LED_GREEN};

void LED_init(void);

void LED_On(u16 led_colour);

void LED_Off(u16 led_colour);

void LED_OffAll(void);

void LED_OnAll(void);

void LED_Flow(void);

void LED_Back(void);

// ... existing code ...
void LED_Blink(u16 led_colour);

void LED_Toggole(u16 led);

#endif /* __LED_H__ */


