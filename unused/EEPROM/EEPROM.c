#include "EEPROM.h"
#include "IIC.h"
#include "SysTick.h"

#define EEPROM_ADDR_W 0xa0
#define EEPROM_ADDR_R 0xa1

#define PAGE_SIZE 16

void EEPROM_PageBytes(uint8_t addr, uint8_t *byte, uint8_t size)
{
    // 发送起始信号
    IIC_Start();

    // 发送一个字节（从设备地址＋读写标识）
    IIC_SendByte(EEPROM_ADDR_W);

    // 接受ACK
    IIC_ReceiveAck();

    // 发送一个字节（内存地址）
    IIC_SendByte(addr);

    // 接受ACK
    IIC_ReceiveAck();

    // 循环写入字节数据
    for (uint8_t i = 0; i < size; i++)
    {
        // 发送一个字节
        IIC_SendByte(byte[i]);
        IIC_ReceiveAck();
    }
    IIC_Stop();

    SysTick_Delay_ms(10);
}
void EEPROM_WriteBytes(uint8_t addr, uint8_t *byte, uint8_t size)
{
    // 计算当前页可写入的字节数
    uint8_t reamin = PAGE_SIZE - addr % PAGE_SIZE;
    // 比较大小
    if (reamin >= size)
    {
        // 在当前页可以将所有的字节写入
        EEPROM_PageBytes(addr, byte, size);
    }
    else
    {
        // 当前页只能写一部分，需要进行换页写
        // 先将当前页写满
        EEPROM_PageBytes(addr, byte, reamin);

        // 再跨页写
        // 计算下一页写入的地址
        addr = addr + reamin;
        // 计算下一页写入的字节的位置
        byte += reamin;
        // 计算剩余长度
        size -= reamin;

        EEPROM_WriteBytes(addr, byte, size);
    }
}

void EEPROM_ReadBytes(uint8_t addr, uint8_t *byte, uint8_t size)
{

    IIC_Start();

    IIC_SendByte(EEPROM_ADDR_W);

    IIC_ReceiveAck();

    IIC_SendByte(addr);

    IIC_ReceiveAck();

    IIC_Start();

    IIC_SendByte(EEPROM_ADDR_R);
    IIC_ReceiveAck();

    for (uint8_t i = 0; i < size; i++)
    {
        byte[i] = IIC_ReceiveByte();
        if (i == size - 1)
        {
            // 发送NACK
            IIC_SendAck(1);
        }
        else
        {
            // 发送ACK
            IIC_SendAck(0);
        }
    }
}
