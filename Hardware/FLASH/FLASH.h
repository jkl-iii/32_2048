#ifndef __FLASH_H__
#define __FLASH_H__
#include "stm32f10x.h"
void FLASH_Init(void);

void FLASH_GetID(uint8_t *mfid, uint16_t *did);
void FLASH_Sector_Erase(uint8_t blockaddress, uint8_t sectoraddress);
void FLASH_WriteBytes(uint8_t blockaddress, uint8_t sectoraddress, uint8_t pageaddress, uint8_t address, uint8_t *bytes, uint32_t len);
void FLASH_ReadBytes(uint8_t blockaddress, uint8_t sectoraddress, uint8_t pageaddress, uint8_t address, uint8_t *bytes, uint32_t len);

void FLASH_Erase(void);

#endif /* __FLASH_H__ */
