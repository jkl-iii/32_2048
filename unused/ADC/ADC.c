#include "ADC.h"
#include "stm32f10x.h"
#include "DMA.h"
void ADC_Init(void)
{
    //*1开启时钟
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;

    //*2限定ADC时钟频率 因为默认72 但是只支持最高14
    // 时钟控制寄存器rcc。cr$![截图](../../image_comments/image_30.png)（内部和外部的高速时钟 跟本次项目无关）
    // 时钟配置寄存器 rcc。cfgr$![截图](../../image_comments/image_31.png)
    // ADCPRE$![截图](../../image_comments/image_32.png)(只能小于 不能大于)
    // RCC->CFGR|=RCC_CFGR_ADCPRE_1;
    // RCC->CFGR&=~RCC_CFGR_ADCPRE_0;
    RCC->CFGR &= ~RCC_CFGR_ADCPRE_DIV6;

    //*3.1配置引脚 PC0 模拟输入
    GPIOC->CRL &= ~GPIO_CRL_MODE0;
    GPIOC->CRL &= ~GPIO_CRL_CNF0;

    //*3.2配置引脚 PC2 模拟输入
    GPIOC->CRL &= ~GPIO_CRL_MODE2;
    GPIOC->CRL &= ~GPIO_CRL_CNF2;

    //*4ADC寄存器
    // 通道组中通道的数量（该项目为两个）
    // ADC规则序列寄存器SQR1$![截图](../../image_comments/SQR_01.png)
    // L规则通道组的长度$![截图](../../image_comments/L_01.png)
    ADC1->SQR1 &= ~ADC_SQR1_L;
    ADC1->SQR1 |= ADC_SQR1_L_0;
    // 每个通道放在哪（规则序列寄存器SQRX）(通道在组中的位置 )
    //$![截图](../../image_comments/image_40.png)
    ADC1->SQR3 |= 10;
    ADC1->SQR3 |= 12 << 5;

    // 控制寄存器CR1
    //$![截图](../../image_comments/image_34.png)
    // SCAN$![截图](../../image_commentimage_35.png)
    ADC1->CR1 |= ADC_CR1_SCAN; // 扫描
    // 控制寄存器CR2
    //$![截图](../../image_comments/image_36.png)
    // ALIGN数据对齐$![截图](../../image_comments/ALIGN_01.png)
    ADC1->CR2 &= ~ADC_CR2_ALIGN; // 右对齐

    // CONT连续转换$![截图](../../image_comments/image_42.png)
    ADC1->CR2 |= ADC_CR2_CONT;

    // 转换时间公式$![截图](../../image_comments/image_39.png)
    // 采样事件寄存器SMPR1
    //$![截图](../../image_comments/image_37.png)
    // 采样时间的取值$![截图](../../image_comments/image_38.png)
    ADC1->SMPR1 &= ~ADC_SMPR1_SMP10;
    ADC1->SMPR1 &= ~ADC_SMPR1_SMP12;
}

void ADC_Start(void)
{
    // ADON开关A/D转换器$![截图](../../image_comments/ADON_01.png)
    ADC1->CR2 |= ADC_CR2_ADON; // 摁一次只是唤醒
    // 校准
    //$![截图](../../image_comments/image_44.png)
    ADC1->CR2 |= ADC_CR2_CAL;
    while ((ADC1->CR2 & ADC_CR2_CAL))
        ;                      // 等待到校准完成才跳转到开启转换
    ADC1->CR2 |= ADC_CR2_ADON; // 再一次才是开始转换
    //*判断转换状态
    // 状态寄存器SR
    //$![截图](../../image_comments/image_33.png)
    // EOC$![截图](../../image_comments/EOC_01.png)
    while ((ADC1->SR & ADC_SR_EOC) == 0)
        ;
}
void ADC_DMA_Init(void)
{
    // 使用DMA通道完成外设到存储(RAM)之间的数据传输

    // 使能

    RCC->AHBENR |= RCC_AHBENR_DMA1EN; // 存储到存储的通道 默认使用第一个通道的第一个
    // 配置DMA(寄存器)
    //! 此处注意涉及到Usart使用的通道就会改变 因为它有设定好的通道如下图

    DMA1_Channel1->CCR &= ~DMA_CCR1_MEM2MEM; // bu启用存储到存储

    DMA1_Channel1->CCR &= ~DMA_CCR1_MSIZE_1;
    DMA1_Channel1->CCR |= DMA_CCR1_MSIZE_0;

    DMA1_Channel1->CCR &= ~DMA_CCR1_PSIZE_1;
    DMA1_Channel1->CCR |= DMA_CCR1_PSIZE_0;

    DMA1_Channel1->CCR &= ~DMA_CCR1_DIR; // 从外设读（ADC->MEM）

    DMA1_Channel1->CCR |= DMA_CCR1_MINC;
    DMA1_Channel1->CCR &= ~DMA_CCR1_PINC;

    // 增加DMA循环(到尾巴以后自动复位)
    DMA1_Channel1->CCR |= DMA_CCR1_CIRC;
    //

    ADC1->CR2 |= ADC_CR2_DMA;

    // // 中断开关 （3个）

    // //! 变长不需要中断，使用Usart的空闲中断来实现
    // DMA1_Channel1->CCR |= DMA_CCR1_TCIE; // 开启传输完成中断

    // NVIC_SetPriorityGrouping(3);
    // NVIC_SetPriority(DMA1_Channel1_IRQn, 3);
    // NVIC_EnableIRQ(DMA1_Channel1_IRQn);
}
void ADC_DMA_Start(uint32_t ADCaddress, uint32_t Ramaddress, uint16_t len)
{
    DMA1_Channel1->CPAR = ADCaddress;
    DMA1_Channel1->CMAR = Ramaddress;
    DMA1_Channel1->CNDTR = len;
    DMA1_Channel1->CCR |= DMA_CCR1_EN;
}

double ADC_GetValue(void)
{
    // 规则数据寄存器DR
    //$![截图](../../image_comments/image_41.png)
    return (3.3 * ADC1->DR) / 4095;
}
