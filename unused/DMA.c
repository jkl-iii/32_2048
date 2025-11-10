#include "DMA.h"
#include "stdio.h"

uint8_t dma_transmit_complete = 0;
// 1、准备工作 （将数据传输的环境准备好）（rAm 存储  rom外设）
void DMA_Mem2Mem_Init(void)
{
    // 使用DMA通道完成存储(ROM)到存储(RAM)之间的数据传输

    // 使能
    //$![截图](../image_comments/image_18.png)
    RCC->AHBENR |= RCC_AHBENR_DMA1EN;
    // 配置DMA(寄存器)
    // !存储到存储的通道 默认使用第一个通道的第一个
    // 通道配置寄存器CCRX$![截图](../image_comments/image_20.png)
    // MEM2MEM$![截图](../image_comments/image_21.png)
    DMA1_Channel1->CCR |= DMA_CCR1_MEM2MEM; // 启用存储到存储
    // PL$![截图](../image_comments/PL_01.png)
    // MSIZE$![截图](../image_comments/MSIZE_01.png)（存储的数据宽度）
    DMA1_Channel1->CCR &= ~DMA_CCR1_MSIZE; // 8
    // PSIZE$![截图](../image_comments/PSIZE_01.png)(外设的数据宽度)
    DMA1_Channel1->CCR &= ~DMA_CCR1_PSIZE; // 8
    // DIR$![截图](../image_comments/DIR_01.png)(方向)
    DMA1_Channel1->CCR &= ~DMA_CCR1_DIR; // 从外设读（ROM->RAM）
    // 中断开关 （3个）
    //$![截图](../image_comments/image_22.png)(此处用传输完成就行了)
    DMA1_Channel1->CCR |= DMA_CCR1_TCIE; // 开启传输完成中断

    NVIC_SetPriorityGrouping(3);
    NVIC_SetPriority(DMA1_Channel1_IRQn, 3);
    NVIC_EnableIRQ(DMA1_Channel1_IRQn);
}

void DMA_Mem2Usart_Init(void)
{

    // 使用DMA通道完成存储(RAM)到外设（USart）之间的数据传输

    // 使能
    //$![截图](../image_comments/image_18.png)
    RCC->AHBENR |= RCC_AHBENR_DMA1EN; // 存储到存储的通道 默认使用第一个通道的第一个
    // 配置DMA(寄存器)
    //! 此处注意涉及到Usart使用的通道就会改变 因为它有设定好的通道如下图
    //$![截图](../image_comments/image_27.png)

    // 通道配置寄存器CCRX$![截图](../image_comments/image_20.png)
    // MEM2MEM$![截图](../image_comments/image_21.png)
    DMA1_Channel4->CCR &= ~DMA_CCR4_MEM2MEM; // bu启用存储到存储
    // PL$![截图](../image_comments/PL_01.png)
    // MSIZE$![截图](../image_comments/MSIZE_01.png)（存储的数据宽度）
    DMA1_Channel4->CCR &= ~DMA_CCR4_MSIZE; // 8
    // PSIZE$![截图](../image_comments/PSIZE_01.png)(外设的数据宽度)
    DMA1_Channel4->CCR &= ~DMA_CCR4_PSIZE; // 8
    // DIR$![截图](../image_comments/DIR_01.png)(方向)
    DMA1_Channel4->CCR |= DMA_CCR4_DIR; // 从存储读（RAM->Usart）

    DMA1_Channel4->CCR |= DMA_CCR4_MINC; // （只涉及存储的增量）
    DMA1_Channel4->CCR &=~ DMA_CCR4_PINC; // （只涉及存储的增量）



    //!当所有在DMA中的配置完毕以后 发现还是用不了 原因为：
    //需要在Usart中开启响应的DMA配置 Usart才会使用DMA
    //$![截图](../image_comments/image_28.png)(这两个在Usart的CR3中)
    USART1->CR3|=USART_CR3_DMAT;

    // 中断开关 （3个）
    //$![截图](../image_comments/image_22.png)(此处用传输完成就行了)
    DMA1_Channel4->CCR |= DMA_CCR4_TCIE; // 开启传输完成中断

    NVIC_SetPriorityGrouping(3);
    NVIC_SetPriority(DMA1_Channel4_IRQn, 3);
    NVIC_EnableIRQ(DMA1_Channel4_IRQn);
}
void DMA_Usart2UMem_Init(void)
{
        // 使用DMA通道完成外设（USart）到存储(RAM)之间的数据传输

    // 使能
    //$![截图](../image_comments/image_18.png)
    RCC->AHBENR |= RCC_AHBENR_DMA1EN; // 存储到存储的通道 默认使用第一个通道的第一个
    // 配置DMA(寄存器)
    //! 此处注意涉及到Usart使用的通道就会改变 因为它有设定好的通道如下图
    //$![截图](../image_comments/image_27.png)

    // 通道配置寄存器CCRX$![截图](../image_comments/image_20.png)
    // MEM2MEM$![截图](../image_comments/image_21.png)
    DMA1_Channel5->CCR &= ~DMA_CCR5_MEM2MEM; // bu启用存储到存储
    // PL$![截图](../image_comments/PL_01.png)
    // MSIZE$![截图](../image_comments/MSIZE_01.png)（存储的数据宽度）
    DMA1_Channel5->CCR &= ~DMA_CCR5_MSIZE; // 8
    // PSIZE$![截图](../image_comments/PSIZE_01.png)(外设的数据宽度)
    DMA1_Channel5->CCR &= ~DMA_CCR5_PSIZE; // 8
    // DIR$![截图](../image_comments/DIR_01.png)(方向)
    DMA1_Channel5->CCR &= ~DMA_CCR5_DIR; // 从外设读（Usart->DMA）

    DMA1_Channel5->CCR |= DMA_CCR5_MINC; // （只涉及存储的增量）
    DMA1_Channel5->CCR &=~ DMA_CCR5_PINC; // （只涉及存储的增量）
    
    //增加DMA循环(到尾巴以后自动复位)
    DMA1_Channel5->CCR |= DMA_CCR5_CIRC; 
    //

    //!当所有在DMA中的配置完毕以后 发现还是用不了 原因为：
    //需要在Usart中开启响应的DMA配置 Usart才会使用DMA
    //$![截图](../image_comments/image_28.png)(这两个在Usart的CR3中)
    USART1->CR3|=USART_CR3_DMAR;

    // 中断开关 （3个）
    //$![截图](../image_comments/image_22.png)(此处用传输完成就行了)
  //!变长不需要中断，使用Usart的空闲中断来实现
    // DMA1_Channel5->CCR |= DMA_CCR5_TCIE; // 开启传输完成中断

    // NVIC_SetPriorityGrouping(3);
    // NVIC_SetPriority(DMA1_Channel5_IRQn, 3);
    // NVIC_EnableIRQ(DMA1_Channel5_IRQn);
}
// void DMA1_Channel5_IRQHandler(void)
// {

//     // 中断标志寄存器$![截图](../image_comments/image_19.png)
//     if (DMA1->ISR & DMA_ISR_TCIF5)
//     {
//         DMA1->IFCR |= DMA_IFCR_CTCIF5;
//         dma_transmit_complete = 1;


//         // 关闭DMA通道
//         // DMA1_Channel5->CCR &= ~DMA_CCR5_EN;
//     }
// }
void DMA1_Channel4_IRQHandler(void)
{

    // 中断标志寄存器$![截图](../image_comments/image_19.png)
    if (DMA1->ISR & DMA_ISR_TCIF4)
    {
        DMA1->IFCR |= DMA_IFCR_CTCIF4;
        dma_transmit_complete = 1;
        // 关闭DMA通道
        DMA1_Channel4->CCR &= ~DMA_CCR4_EN;
    }
}
void DMA1_Channel1_IRQHandler(void)
{

    // 中断标志寄存器$![截图](../image_comments/image_19.png)
    if (DMA1->ISR & DMA_ISR_TCIF1)
    {
        DMA1->IFCR |= DMA_IFCR_CTCIF1;
        dma_transmit_complete = 1;
        // 关闭DMA通道
        DMA1_Channel1->CCR &= ~DMA_CCR1_EN;
    }
}

void DMA_Usart2Mem_Transmit(uint32_t usartAddress, uint32_t ramAddress, uint16_t length)
{
        //*外设地址(ROM)
    //$![截图](../image_comments/image_24.png)
    DMA1_Channel5->CPAR = usartAddress;
    //*存储器地址(RAM)
    //$![截图](../image_comments/image_25.png)
    DMA1_Channel5->CMAR = ramAddress;
    //*传输数量
    //$![截图](../image_comments/image_23.png)
    DMA1_Channel5->CNDTR = length;
    // EN$![截图](../image_comments/EN_01.png)
    DMA1_Channel5->CCR |= DMA_CCR5_EN;

    
}

void DMA_Mem2Usart_Transmit(uint32_t usartAddress, uint32_t ramAddress, uint16_t length)
{
    //*外设地址(ROM)
    //$![截图](../image_comments/image_24.png)
    DMA1_Channel4->CPAR = usartAddress;
    //*存储器地址(RAM)
    //$![截图](../image_comments/image_25.png)
    DMA1_Channel4->CMAR = ramAddress;
    //*传输数量
    //$![截图](../image_comments/image_23.png)
    DMA1_Channel4->CNDTR = length;
    // EN$![截图](../image_comments/EN_01.png)
    DMA1_Channel4->CCR |= DMA_CCR4_EN;
}

// 2、数据传输
void DMA_Mem2Mem_Transmit(uint32_t romAddress, uint32_t ramAddress, uint16_t length)
{

    //*外设地址(ROM)
    //$![截图](../image_comments/image_24.png)
    DMA1_Channel1->CPAR = romAddress;

    //*存储器地址(RAM)
    //$![截图](../image_comments/image_25.png)
    DMA1_Channel1->CMAR = ramAddress;
    //*传输数量
    //$![截图](../image_comments/image_23.png)
    DMA1_Channel1->CNDTR = length;
    // 要开启地址增量模式 否则地址不动  每次传输都在同一个位置MINC PINC
    // 地址增量$![截图](../image_comments/image_26.png)
    DMA1_Channel1->CCR |= DMA_CCR1_MINC;
    DMA1_Channel1->CCR |= DMA_CCR1_PINC;
    // EN$![截图](../image_comments/EN_01.png)
    DMA1_Channel1->CCR |= DMA_CCR1_EN;
}
