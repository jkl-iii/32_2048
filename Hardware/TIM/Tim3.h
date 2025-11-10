#ifndef __TIM3_H__
#define __TIM3_H__
#include "stm32f10x.h"
void TIM3_Init(void);
void TIM3_Start(void);
void TIM3_Stop(void);
void TIM3_SetDuty(uint8_t duty);
void TIM3_SetDuty1(void);
#endif /* __TIM3_H__ */

