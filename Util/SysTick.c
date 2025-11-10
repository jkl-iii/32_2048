#include "SysTick.h"
#include "stm32f10x.h"
#include "LED.h"
void Dri_SysTick_Init(void)
{
    // 开启时钟
    // *因为滴答定时器是内核上的定时器所以不需要启用时钟
    // 设置滴答定时器的重装载的值（分频）(此计时器最高24位 即16777215)
    // 72000000/72000=1000HZ
    // 由于周期性 所以减一
    SysTick->LOAD = 71999;
    // 滴答定时器的控制
    SysTick->CTRL |= SysTick_CTRL_CLKSOURCE; // 选择SysTick时钟源: 1=内核时钟(FCLK)
    SysTick->CTRL |= SysTick_CTRL_TICKINT;   // 定时器中断开关
    SysTick->CTRL |= SysTick_CTRL_ENABLE;    // 定时器开关
    ////tudo SysTick->CTRL =7;

    // 管理中断
    // STM32芯片的內部优先级采用4 Bit来控制
    // 但是优先级分为 1级优先级（抢占优先级，父优先级），2级优先级（响应优先级 子优先级）
    //! 中断嵌套：抢占优先级高的中断可以打断抢占优先级低的中断先执行，响应优先级没有高低之分，无法打断
    // 为了简单使用优先级操作，将4个比特位全部设置为抢占优先级使用
    // 3 全抢占 无响应
    // 4 3抢占  1响应
    // 5  2抢占 2响应
    // 6  1抢占 3响应
    // 7 无抢占 全响应
    NVIC_SetPriorityGrouping(3); // 无响应
    // IRQ  :Interrupt Request
    NVIC_SetPriority(SysTick_IRQn, 0);
    // * 因为滴答定时器是内核上的定时器所以不需要开启中断

    // LED_On(LED_YELLOW);
}

// 执行中断程序

uint16_t cnt = 0;
void SysTick_Handler(void)
{
    cnt++;
    if (cnt == 500)
    {
        LED_Toggole(LED_YELLOW);
        cnt = 0;
    }
}
