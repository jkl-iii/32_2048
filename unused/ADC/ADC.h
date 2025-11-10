#ifndef __ADC_H__
#define __ADC_H__
#include "stm32f10x.h"
void ADC_Init(void);

void ADC_Start(void);
double ADC_GetValue(void);
void ADC_DMA_Init(void);
void ADC_DMA_Start(uint32_t ADCaddress, uint32_t Ramaddress, uint16_t len);
#endif /* __ADC_H__ */
