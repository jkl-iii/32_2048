#ifndef __USART_H__
#define __USART_H__
#include "stdint.h"

void USART_Init(void);

void USART_SendByte(uint8_t byte);
void USART_SendString(uint8_t *str,uint8_t len);

uint8_t USART_ReceiveByte(void);
uint8_t USART_ReceiveString(uint8_t *str);

#endif /* __USART_H__ */
