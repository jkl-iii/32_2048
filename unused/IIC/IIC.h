#ifndef __IIC_H__
#define __IIC_H__
#include "stdint.h"
#include "stm32f10x.h"

#define SCL PB10;

void IIC_Init(void);

void IIC_Start(void);

void IIC_Stop(void);

void IIC_SendByte(uint8_t byte);

uint8_t IIC_ReceiveByte(void);

void IIC_SendAck(uint8_t ack);

uint8_t IIC_ReceiveAck(void);




#endif /* __IIC_H__ */
