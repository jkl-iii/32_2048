#include "IIC.h"
#include "SysTick.h"

#define SDA_HIGH GPIOB->ODR |= GPIO_ODR_ODR11
#define SCL_HIGH GPIOB->ODR |= GPIO_ODR_ODR10
#define SDA_LOW GPIOB->ODR &= ~GPIO_ODR_ODR11
#define SCL_LOW GPIOB->ODR &= ~GPIO_ODR_ODR10

#define IIC_DELAY SysTick_Delay_us(10)

void IIC_Init(void)
{
    // 开启GPIOB 时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    // 引脚的工作模式
    // PB10 PB11通用开漏输出
    //   MODE10 MODE11   11
    //   CNF10  CNF11    01
    GPIOB->CRH |= GPIO_CRH_MODE10;
    GPIOB->CRH |= GPIO_CRH_MODE11;
    GPIOB->CRH |= GPIO_CRH_CNF10_0;
    GPIOB->CRH |= GPIO_CRH_CNF11_0;
    GPIOB->CRH &= ~GPIO_CRH_CNF11_1;
    GPIOB->CRH &= ~GPIO_CRH_CNF10_1;
}

void IIC_Start(void)
{
    // 拉高 SDA
    SCL_HIGH;
    // 拉高 SCL
    SDA_HIGH;
    // 延迟
    IIC_DELAY;
    // 拉低 SDA
    SDA_LOW;
    // 延迟
    IIC_DELAY;
}

void IIC_Stop(void)
{
    // 拉低SDA
    SDA_LOW;
    // 拉高SCL
    SCL_HIGH;
    // 延迟
    IIC_DELAY;
    // 拉高SDA
    SDA_HIGH;
    // 延迟
    IIC_DELAY;
}

void IIC_SendByte(uint8_t byte)
{

    for (uint8_t i = 0; i < 8; i++)
    {
        //! 准备数据
        // 拉低SDA
        SDA_LOW;
        // 拉低SCL
        SCL_LOW;
        // 延迟
        IIC_DELAY;
        // 按照实际要发送的数据 0或1 拉低或者拉高SDA
        if (byte & 0x80)
        {
            SDA_HIGH;
        }
        else
        {
            SDA_LOW;
        }
        byte <<= 1;
        // 延迟
        IIC_DELAY;

        //! 采集数据
        // 拉高SCL
        SCL_HIGH;
        // 延迟
        IIC_DELAY;
        // SCL拉低
        SCL_LOW;
        // 延迟
        IIC_DELAY;
    }
}

uint8_t IIC_ReceiveByte(void)
{
    // 主设备放权给从设备  由于其他设备读操作时 传递的地址信号最后一位为 1  既读  所以SDA不需要手动置1
    //// SDA_HIGH;
    uint8_t byte = 0;
    for (uint8_t i = 0; i < 8; i++)
    {
        // 拉低SCL
        SCL_LOW;
        // 延迟
        IIC_DELAY;

        // 拉高SCL
        SCL_HIGH;
        // 延迟
        IIC_DELAY;

        // 读取SDA 的电平状态

        byte <<= 1;
        // 当SDA是高电平的时候进入if内 给byte赋值1 如果不是1则不进入
        // 由于byte初始值为0  所以不需要手动给0不给1  就是0
        if (GPIOB->IDR & GPIO_IDR_IDR11)
        {
            // SDA是高电平
            byte |= 0x01;
        }
        // 延迟
        IIC_DELAY;
        // 拉低SCL
        SCL_LOW;
        // 延迟
        IIC_DELAY;
    }
    return byte;
}

void IIC_SendAck(uint8_t ack)
{
    //! 准备数据
    // 拉低SDA
    SDA_LOW;
    // 拉低SCL
    SCL_LOW;
    // 延迟
    IIC_DELAY;
    // 按照实际要发送的数据 0或1 拉低或者拉高SDA
    if (ack)
    {
        SDA_HIGH;
    }
    else
    {
        SDA_LOW;
    }
    // 延迟
    IIC_DELAY;

    //! 采集数据
    // 拉高SCL
    SCL_HIGH;
    // 延迟
    IIC_DELAY;
    // SCL拉低
    SCL_LOW;
    // 延迟
    IIC_DELAY;

    // 如果ACK是0 主设备需要将SDA拉高 释放SDA线，从设备才能控制SDA继续给主设备发送信息
    if (!ack)
    {
        // 拉高SDA
        SDA_HIGH;
        // 延迟
        IIC_DELAY;
    }
}

uint8_t IIC_ReceiveAck(void)
{
    uint8_t ack;
    // 拉低SCL
    SCL_LOW;
    // 延迟
    IIC_DELAY;

    // 拉高SCL
    SCL_HIGH;
    // 延迟
    IIC_DELAY;

    // 读取SDA 的电平状态

    // 当SDA是高电平的时候进入if内 给byte赋值1 如果不是1则不进入
    // 由于byte初始值为0  所以不需要手动给0不给1  就是0
    ack = (GPIOB->IDR & GPIO_IDR_IDR11)?1:0;

    // 延迟
    IIC_DELAY;
    // 拉低SCL
    SCL_LOW;
    // 延迟
    IIC_DELAY;

    return ack;
}
