#include "key.h"
#include "SysTick.h"
#include "led.h"
#include "USART.h"
extern uint8_t move_dir;
extern uint8_t flag;
extern uint8_t level;
void key_Start(void)
{
    EXTI->RTSR |= EXTI_RTSR_TR10;
    EXTI->FTSR |= EXTI_RTSR_TR8;
    EXTI->RTSR |= EXTI_RTSR_TR11;
    EXTI->FTSR |= EXTI_RTSR_TR9;
}
void key_Stop(void)
{
    EXTI->RTSR &= ~EXTI_RTSR_TR10;
    EXTI->FTSR &= ~EXTI_RTSR_TR8;
    EXTI->RTSR &= ~EXTI_RTSR_TR11;
    EXTI->FTSR &= ~EXTI_RTSR_TR9;
}

void Key_Init(void)
{
    // 首先 开时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPFEN;
    // 开AFIO的时钟
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

    // 配置引脚工作模式
    // sw5 key3  PF10
    // MODE10 :00
    // CNF10: 10
    // ODR: 00
    GPIOF->CRH &= ~GPIO_CRH_MODE10;
    GPIOF->CRH |= GPIO_CRH_CNF10_1;
    GPIOF->CRH &= ~GPIO_CRH_CNF10_0;
    GPIOF->ODR &= ~GPIO_ODR_ODR10;

    // sw3 key1  PF8
    // MODE10 :00
    // CNF10: 10
    // ODR: 1
    GPIOF->CRH &= ~GPIO_CRH_MODE8;
    GPIOF->CRH |= GPIO_CRH_CNF8_1;
    GPIOF->CRH &= ~GPIO_CRH_CNF8_0;
    GPIOF->ODR |= GPIO_ODR_ODR8;

    // sw6 key4  PF11
    // MODE10 :00
    // CNF10: 10
    // ODR: 00
    GPIOF->CRH &= ~GPIO_CRH_MODE11;
    GPIOF->CRH |= GPIO_CRH_CNF11_1;
    GPIOF->CRH &= ~GPIO_CRH_CNF11_0;
    GPIOF->ODR &= ~GPIO_ODR_ODR11;

    // sw4 key2  PF9
    // MODE10 :00
    // CNF10: 10
    // ODR: 1
    GPIOF->CRH &= ~GPIO_CRH_MODE9;
    GPIOF->CRH |= GPIO_CRH_CNF9_1;
    GPIOF->CRH &= ~GPIO_CRH_CNF9_0;
    GPIOF->ODR |= GPIO_ODR_ODR9;
    // 中断相关配置
    // AFIO
    // 先重置相应位置
    AFIO->EXTICR[2] &= ~AFIO_EXTICR3_EXTI10;
    AFIO->EXTICR[2] |= AFIO_EXTICR3_EXTI10_PF;

    AFIO->EXTICR[2] &= ~AFIO_EXTICR3_EXTI8;
    AFIO->EXTICR[2] |= AFIO_EXTICR3_EXTI8_PF;

    AFIO->EXTICR[2] &= ~AFIO_EXTICR3_EXTI11;
    AFIO->EXTICR[2] |= AFIO_EXTICR3_EXTI11_PF;

    AFIO->EXTICR[2] &= ~AFIO_EXTICR3_EXTI9;
    AFIO->EXTICR[2] |= AFIO_EXTICR3_EXTI9_PF;
    // EXTI
    key_Start();
    // EXTI->RTSR |= EXTI_RTSR_TR10;
    // EXTI->FTSR |= EXTI_RTSR_TR8;
    // EXTI->RTSR |= EXTI_RTSR_TR11;
    // EXTI->FTSR |= EXTI_RTSR_TR9;
    // 中断屏蔽寄存器
    EXTI->IMR |= EXTI_IMR_MR10;
    EXTI->IMR |= EXTI_IMR_MR8;
    EXTI->IMR |= EXTI_IMR_MR11;
    EXTI->IMR |= EXTI_IMR_MR9;

    // NVIC
    // 设置中断优先级组
    NVIC_SetPriorityGrouping(3); // 3:只有抢占优先级
    // 设置中断优先级
    NVIC_SetPriority(EXTI15_10_IRQn, 3); //
    NVIC_SetPriority(EXTI9_5_IRQn, 3);   //

    // 启用中断
    NVIC_EnableIRQ(EXTI15_10_IRQn);
    NVIC_EnableIRQ(EXTI9_5_IRQn);
}

// 中断处理函数

void EXTI15_10_IRQHandler(void)
{
    // 3654
    if ((EXTI->PR & EXTI_PR_PR10)) // 向左
    {
        // 复位操作
        EXTI->PR |= EXTI_PR_PR10;
        // 按键消抖
        SysTick_Delay_ms(10);
        // 判断是否高电平
        if (GPIOF->IDR & GPIO_IDR_IDR10)
        {
            while ((GPIOF->IDR & GPIO_IDR_IDR10))
                ;
            move_dir = 5;
            level = 1;
        }
    }
    if ((EXTI->PR & EXTI_PR_PR11)) // 向右
    {
        // 复位操作
        EXTI->PR |= EXTI_PR_PR11;
        // 按键消抖
        SysTick_Delay_ms(10);
        // 判断是否高电平
        if (GPIOF->IDR & GPIO_IDR_IDR11)
        {
            while ((GPIOF->IDR & GPIO_IDR_IDR11))
                ;
            move_dir = 6;
            level = 2; // hard
        }
    }
}
void EXTI9_5_IRQHandler(void)
{
    if (EXTI->PR & EXTI_PR_PR8) // 向下
    {
        // 复位操作
        EXTI->PR |= EXTI_PR_PR8;
        // 按键消抖
        SysTick_Delay_ms(10);
        // 判断是否低电平
        if ((GPIOF->IDR & GPIO_IDR_IDR8) == 0)
        {
            while ((GPIOF->IDR & GPIO_IDR_IDR8) == 0)
                ;
            move_dir = 3;
        }
    }
    if (EXTI->PR & EXTI_PR_PR9) // 向上
    {
        // 复位操作
        EXTI->PR |= EXTI_PR_PR9;
        // 按键消抖
        SysTick_Delay_ms(10);
        // 判断是否低电平
        if ((GPIOF->IDR & GPIO_IDR_IDR9) == 0)
        {
            while ((GPIOF->IDR & GPIO_IDR_IDR9) == 0)
                ;
            move_dir = 4;
            flag = 0;
        }
    }
}
