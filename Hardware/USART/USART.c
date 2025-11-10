#include "USART.h"
#include "stm32f10x.h"
#include "string.h"
#include "Delay.h"

// 定义全局变量，替换原来的extern声明
uint8_t buffer[100];
uint8_t buffer_size;
uint8_t is_receive;

void USART_Init(void)
{
    // 开启时钟
    // PA9 PA10 GPIOA
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    // 设置引脚的工作模式
    // PA9  输出  推挽输出 片上外设所以是 复用推挽输出模式
    //  mode9   11
    //  cnf9    10
    GPIOA->CRH |= GPIO_CRH_MODE9;
    GPIOA->CRH |= GPIO_CRH_CNF9_1;
    GPIOA->CRH &= ~GPIO_CRH_CNF9_0;

    // PA10 输入 浮空输入
    GPIOA->CRH &= ~GPIO_CRH_MODE10;
    GPIOA->CRH &= ~GPIO_CRH_CNF10_1;
    GPIOA->CRH |= GPIO_CRH_CNF10_0;

    // mode10 00
    // cnf10  01
    // USART1相关配置
    // BRR 波特寄存器
    USART1->BRR = 0x271;
    // CR1 控制寄存器1
    USART1->CR1 |= USART_CR1_UE; // 使能
    USART1->CR1 &= ~USART_CR1_M; // 字长 选择的一个起始位 ，八个数据位

    USART1->CR1 |= USART_CR1_TE; // 发送使能
    USART1->CR1 |= USART_CR1_RE; // 接受使能

    // CR2 2
    // 停止位
    USART1->CR2 &= ~USART_CR2_STOP;
    // 开中断
    USART1->CR1 |= USART_CR1_RXNEIE;
    USART1->CR1 |= USART_CR1_IDLEIE;

    // NVIC

    // 优先级组
    NVIC_SetPriorityGrouping(3);

    // 优先级
    NVIC_SetPriority(USART1_IRQn, 5);
    // 启动中断
    NVIC_EnableIRQ(USART1_IRQn);
}

void USART1_IRQHandler()
{
    if ((USART1->SR & USART_SR_RXNE))
    {
        // 接收缓冲区非空中断
        buffer[buffer_size++] = USART1->DR;
        
    }
    else if (USART1->SR & USART_SR_IDLE)
    {
        // 总线空闲中断
        is_receive = 1;
        USART1->SR;
        USART1->DR;
    }
}



void USART_SendByte(uint8_t byte)
{
    // TXE 检测发送寄存器中是否为空
    while ((USART1->SR & USART_SR_TXE) == 0)
        ;

    USART1->DR = byte;
}
void USART_SendString(uint8_t *str, uint8_t len)
{
    for (uint8_t i = 0; i < len; i++)
    {
        USART_SendByte(str[i]);
    }
}

uint8_t USART_ReceiveByte(void)
{
    while (((USART1->SR & USART_SR_RXNE) == 0))
    {
        if (USART1->SR & USART_SR_IDLE)
        {
            return 0;
        }
    }
    return USART1->DR;
}
uint8_t USART_ReceiveString(uint8_t *str)
{
    uint8_t len = 0;
    while ((USART1->SR & USART_SR_IDLE) == 0)
    {
        *str = USART_ReceiveByte();
        if (*str)
        {
            str++;
            len++;
        }
    }
    *str = '\0';
    USART1->DR;
    return len;
}
