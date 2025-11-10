#ifndef __EEPROM_H__
#define __EEPROM_H__
#include "stm32f10x.h"
#include "stdint.h"

void EEPROM_WriteBytes(uint8_t addr, uint8_t *byte,uint8_t size);

void EEPROM_ReadBytes(uint8_t addr, uint8_t *byte,uint8_t size);


#endif /* __EEPROM_H__ */
