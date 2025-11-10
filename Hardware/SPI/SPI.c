#include "SPI.h"
#include "Delay.h"
#define CS_HIGH GPIOC->ODR |= GPIO_ODR_ODR13
#define CS_LOW GPIOC->ODR &= ~GPIO_ODR_ODR13
#define SCK_HIGH GPIOA->ODR |= GPIO_ODR_ODR5
#define SCK_LOW GPIOA->ODR &= ~GPIO_ODR_ODR5
#define MOSI_HIGH GPIOA->ODR |= GPIO_ODR_ODR7
#define MOSI_LOW GPIOA->ODR &= ~GPIO_ODR_ODR7
#define SPI_dey SysTick_Delay_us(5)

#define MISO_READ (GPIOA->IDR & GPIO_IDR_IDR6)

void SPI_Init(void)
{
    // 使用软件方式模拟SPI通信协议（使用引脚来输出高低电平来实现数据传输）
    // 1 开启时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
    // 2 配置引脚
    //$![截图](../../image_comments/image_45.png)
    //*输出
    // !PA5  SCK （复用推挽输出）
    GPIOA->CRL |= GPIO_CRL_MODE5;
    GPIOA->CRL |= GPIO_CRL_CNF5_1;
    GPIOA->CRL &= ~GPIO_CRL_CNF5_0;
    // !PA7  MOSI （复用推挽输出）
    GPIOA->CRL |= GPIO_CRL_MODE7;
    GPIOA->CRL |= GPIO_CRL_CNF7_1;
    GPIOA->CRL &= ~GPIO_CRL_CNF7_0;
    // PC13 CS(片选) （通用推挽输出）
    GPIOC->CRH |= GPIO_CRH_MODE13;
    GPIOC->CRH &= ~GPIO_CRH_CNF13;

    //*输入
    // PA6 MISO （浮空输入）
    GPIOA->CRL &= ~GPIO_CRL_MODE6;
    GPIOA->CRL |= GPIO_CRL_CNF6_0;
    GPIOA->CRL &= ~GPIO_CRL_CNF6_1;
    // //3 配置外设
    // 配置SPI
    //! 配置步骤
    //$![截图](../../image_comments/image_55.png)

    // 控制寄存器CR1
    //$![截图](../../image_comments/image_48.png)
    // *波特率控制 （SPI最高18M）
    //$![截图](../../image_comments/image_49.png)
    SPI1->CR1 |= SPI_CR1_BR_0;
    SPI1->CR1 &= ~SPI_CR1_BR_1;
    SPI1->CR1 &= ~SPI_CR1_BR_2;

    //* 时钟极性和时钟相位
    //$![截图](../../image_comments/image_50.png)  这里采用模式00
    SPI1->CR1 &= ~SPI_CR1_CPOL;
    SPI1->CR1 &= ~SPI_CR1_CPHA;

    // DFF$![截图](../../image_comments/DFF_01.png)(采用8位)
    //*数据帧格式
    SPI1->CR1 &= ~SPI_CR1_DFF;

    //* LSBFIRST$![截图](../../image_comments/LSBFIRST_01.png)(高位优先 就是先发送MSB)
    SPI1->CR1 &= ~SPI_CR1_LSBFIRST;

    // *SSOE在CR2   ss使能
    //$![截图](../../image_comments/image_57.png)
    // $![截图](../../image_comments/image_58.png)
    SPI1->CR2 |= SPI_CR2_SSOE;

    // *主设备选择
    // MSTR$![截图](../../image_comments/MSTR_01.png)
    SPI1->CR1 |= SPI_CR1_MSTR;

    // en$![截图](../../image_comments/en_02.png)(使能)
    //*开启SPI设备
    SPI1->CR1 |= SPI_CR1_SPE;

    // 中断 CR2
    //$![截图](../../image_comments/image_51.png)

    // 状态寄存器 SR
    //$![截图](../../image_comments/image_52.png)
    // BSY$![截图](../../image_comments/BSY_01.png)

    // 数据寄存器DR
    //$![截图](../../image_comments/image_54.png)
}

void SPI_Start(void)
{
    CS_LOW;
    SPI_dey;
}

void SPI_Stop(void)
{
    CS_HIGH;
    SPI_dey;
}

uint8_t SPI_SwapByte(uint8_t txbyte)
{

    uint8_t rxbyte = 0;
    // 发送数据
    //  发送和接收状态
    //$![截图](../../image_comments/image_53.png)
    while ((SPI1->SR & SPI_SR_TXE) == 0)
    {
    }
    SPI1->DR = txbyte;

    // 接收数据
    while ((SPI1->SR & SPI_SR_RXNE) == 0)
    {
    }
    rxbyte = SPI1->DR;
    return rxbyte;

    // uint8_t rxbyte = 0;
    // // 准备数据(高位优先)
    // for (uint8_t i = 0; i < 8; i++)
    // {

    //     if (txbyte & 0x80)
    //     {
    //         MOSI_HIGH;
    //     }
    //     else
    //     {
    //         MOSI_LOW;
    //     }
    //     txbyte = txbyte << 1;
    //     SPI_dey;

    //     SCK_HIGH;
    //     SPI_dey;

    //     // 发送数据
    //     // 接收数据
    //     rxbyte <<= 1;
    //     if (MISO_READ)
    //     {
    //         rxbyte |= 0x01;
    //     }
    //     else
    //     {
    //         rxbyte |= 0x00;
    //     }

    //     SPI_dey;
    //     SCK_LOW;
    //     SPI_dey;
    // }
    // return rxbyte;
}
