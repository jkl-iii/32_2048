#include "Tim6.h"

void TIM6_Init(void)
{
    // 开启时钟
    RCC->APB1ENR |= RCC_APB1ENR_TIM6EN;
    //! 配置定时器
    //*时基单元
    // 初始频率 72000000HZ
    // 预想频率 2Hz
    // 计算方式= 初始频率/预想频率=72000000/2=36000000;
    // 计数器
    // TIM6->CNT;
    // 重装载
    TIM6->ARR = 4999; //(影子寄存器，默认不存在，设置后直接起作用)
    // 预分频
    TIM6->PSC = 7199; //(影子寄存器，但是设置时，会采用临时寄存器缓冲)
    // YELLOW(灭)=             500MS（亮）=500ms（灭）
    // BLUE (灭) = 100us（亮）=500ms（灭）
    // 主要是因为YELLO用的滴答没有分频器

    // 设置寄存器后，马上更新影子寄存器（生成更新事件）
    // 由于一旦更新就会触发中断 所以还是多触发了一次中断服务程序
    // CR1中的![截图](../../image_comments/image02.png)
    TIM6->CR1 |= TIM_CR1_URS;
    TIM6->EGR |= TIM_EGR_UG;

    // 管理中断
    TIM6->DIER |= TIM_DIER_UIE;

    NVIC_SetPriorityGrouping(3);
    NVIC_SetPriority(TIM6_IRQn, 3);
    NVIC_EnableIRQ(TIM6_IRQn);
    // 启动定时器
    TIM6->CR1 |= TIM_CR1_CEN;
    // 执行中断程序

    // LED_Off(LED_BLUE);
}

void TIM6_IRQHandler()
{
    // 中断标志位复位
    TIM6->SR &= ~TIM_SR_UIF;
    LED_Toggole(LED_BLUE);
}
