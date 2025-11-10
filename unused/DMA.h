#ifndef __DMA_H__
#define __DMA_H__

#include "stm32f10x.h"

//存储到存储的初始化
void DMA_Mem2Mem_Init(void);
void DMA_Mem2Usart_Init(void);
void DMA_Usart2UMem_Init(void);
void DMA_Usart2Mem_Transmit(uint32_t usartAddress, uint32_t ramAddress, uint16_t length);
void DMA_Mem2Usart_Transmit(uint32_t usartAddress, uint32_t ramAddress, uint16_t length);

void DMA_Mem2Mem_Transmit(uint32_t romAddress,uint32_t ramAddress,uint16_t length);
#endif /* __DMA_H__ */
