#ifndef __DELAY_H__
#define __DELAY_H__
#include "stm32f10x.h"
void Delay_500ms(void);

void SysTick_Delay_us(uint16_t us);

void SysTick_Delay_ms(uint16_t ms);

void SysTick_Delay_s(uint16_t s);
#endif /* __DELAY_H__ */
