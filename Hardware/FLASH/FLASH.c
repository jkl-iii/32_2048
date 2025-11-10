#include "FLASH.h"
#include "SPI.h"
#include "delay.h"
#include "stdio.h"
#define PAGE_SIZE 256
#define SECTOR_SIZE 16

void FLASH_Init(void)
{
    SPI_Init();
}

void FLASH_GetID(uint8_t *mfid, uint16_t *did)
{
    SPI_Start();

    SPI_SwapByte(0x9f);
    *mfid = SPI_SwapByte(0xff);      // mfid(8)
    *did |= SPI_SwapByte(0xff) << 8; // did(8-15)
    *did |= SPI_SwapByte(0xff);      // did(0-7)

    SPI_Stop();
}
void FLASH_Wait2Idle(void)
{
    SPI_Start();
    SPI_SwapByte(0x05);
    // 读取状态寄存器的BUSY的值  如果为1 则繁忙 如果为0则空闲
    while (SPI_SwapByte(0xFF) & 0x01)
    {
    }
    SPI_Stop();
}
// 扇区擦除

void FLASH_WriteEnable(void)
{
    SPI_Start();
    SPI_SwapByte(0x06);
    SPI_Stop();
}
void FLASH_Writedisable(void)
{
    SPI_Start();
    SPI_SwapByte(0x04);
    SPI_Stop();
}

// ... existing code ...
void FLASH_Sector_Erase(uint8_t blockaddress, uint8_t sectoraddress)
{
    // 计算实际的24位地址
    uint32_t address = (blockaddress << 16) | (sectoraddress << 12);
    
    // 判断繁忙状态
    FLASH_Wait2Idle();
    // 写之前 要开启写使能
    FLASH_WriteEnable();
    // 写数据
    SPI_Start();
    // 发指令
    SPI_SwapByte(0x20);
    // 发24位地址（按MSB到LSB顺序）
    SPI_SwapByte((address >> 16) & 0xFF);
    SPI_SwapByte((address >> 8) & 0xFF);
    SPI_SwapByte(address & 0xFF);

    SPI_Stop();
    //  写之后 要关闭写使能
    FLASH_Writedisable();
    // 擦除周期
    SysTick_Delay_ms(400);
}
// ... existing code ...
void FLASH_Erase(void)
{
    // 判断繁忙状态
    FLASH_Wait2Idle();
    // 写之前 要开启写使能
    FLASH_WriteEnable();
    // 写数据
    SPI_Start();
    // 发指令
    SPI_SwapByte(0x60);
    // 发地址
    SPI_Stop();
    //  写之后 要关闭写使能
    FLASH_Writedisable();
    // 擦除周期
    SysTick_Delay_s(10);
}
void FLASH_WritePage(uint8_t blockaddress, uint8_t sectoraddress, uint8_t pageaddress, uint8_t address, uint8_t *bytes, uint32_t len)
{
    // 判断繁忙状态
    FLASH_Wait2Idle();
    // 写之前 要开启写使能
    FLASH_WriteEnable();
    // 写数据
    SPI_Start();
    // 发指令
    SPI_SwapByte(0x02);
    // 发地址
    SPI_SwapByte(blockaddress);
    SPI_SwapByte((sectoraddress << 4) | pageaddress);
    SPI_SwapByte(address);
    // 发数据
    for (uint8_t i = 0; i < len; i++)
    {
        SPI_SwapByte(bytes[i]);
    }

    SPI_Stop();
    //  写之后 要关闭写使能
    FLASH_Writedisable();
    // 写周期
    SysTick_Delay_ms(3);
}
void FLASH_WriteBytes(uint8_t blockaddress, uint8_t sectoraddress, uint8_t pageaddress, uint8_t address, uint8_t *bytes, uint32_t len)
{
    int len_sub=(address+len)-PAGE_SIZE;
    if(len_sub<=0) {
        FLASH_WritePage(blockaddress,sectoraddress,pageaddress,address,bytes,len);
    }else{
        uint8_t shengyulen=PAGE_SIZE-address;
        FLASH_WritePage(blockaddress,sectoraddress,pageaddress,address,bytes,shengyulen);
        address=0;
        pageaddress+=1;
        len=len-shengyulen;
        bytes+=shengyulen;
        FLASH_WriteBytes(blockaddress,sectoraddress,pageaddress,address,bytes,len);
    }
}



void FLASH_ReadBytes(uint8_t blockaddress, uint8_t sectoraddress, uint8_t pageaddress, uint8_t address, uint8_t *bytes, uint32_t len)
{
    // 判断繁忙状态
    FLASH_Wait2Idle();
    // 读数据
    SPI_Start();
    // 发指令
    SPI_SwapByte(0x03);
    // 发地址
    SPI_SwapByte(blockaddress);
    SPI_SwapByte((sectoraddress << 4) | pageaddress);
    SPI_SwapByte(address);
    // 发数据
    for (uint8_t i = 0; i < len; i++)
    {
        bytes[i] = SPI_SwapByte(0xff);
    }

    SPI_Stop();
}
