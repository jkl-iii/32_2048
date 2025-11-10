#include "Tim4.h"
//$![截图](../../image_comments/image_04.png)
//$![截图](../../image_comments/image_11.png)
void TIM4_Init(void)
{
    // 开启时钟
    RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;

    // 配置引脚
    // PB6 ： 输入（浮空）  上下拉可以检测从0到1 的上升沿但是因为此次用的自带边缘检测器 所以用浮空
    GPIOB->CRL &= ~GPIO_CRL_MODE6;
    GPIOB->CRL &= ~GPIO_CRL_CNF6_1;
    GPIOB->CRL |= GPIO_CRL_CNF6_0;
    // 配置定时器
    //$![截图](../../image_comments/image_05.png)
    // 预分频 72，测量的频率（周期）实际上是1Mhz
    TIM4->PSC = 71;
    TIM4->ARR = 65535;

    //! 配置从模式(将我们的计数器清零 所以不再需要中断来实现逻辑了)
    // 默认没有开启从模式（需要单独配置）
    //$![截图](../../image_comments/image_17.png)
    // ts$![截图](../../image_comments/ts_01.png) 此处用101
    TIM4->SMCR |= TIM_SMCR_TS_2;
    TIM4->SMCR &= ~TIM_SMCR_TS_1;
    TIM4->SMCR |= TIM_SMCR_TS_0;
    // sms$![截图](../../image_comments/sms_01.png) 此处用复位模式 即100
    TIM4->SMCR |= TIM_SMCR_SMS_2;
    TIM4->SMCR &= ~TIM_SMCR_SMS_1;
    TIM4->SMCR &= ~TIM_SMCR_SMS_0;

    // 配置通道
    // TI1s配置 在CR2中
    //$![截图](../../image_comments/image_06.png)
    //$![截图](../../image_comments/image_07.png)  此处设置为0  1的工作比较复杂目前涉及不到
    TIM4->CR2 &= ~TIM_CR2_TI1S;
    // 配置工作模式(输入)
    //$![截图](../../image_comments/image_12.png)
    //$![截图](../../image_comments/image_14.png) 输入来源为TI1 所以为01
    TIM4->CCMR1 |= TIM_CCMR1_CC1S_0;
    TIM4->CCMR1 &= ~TIM_CCMR1_CC1S_1;
    // *iC1F(采用无虑波)
    //$![截图](../../image_comments/image_01.png)
    //*预分频器 （采用 无预分频）
    //$![截图](../../image_comments/image_02.png)

    // 配置上升沿检测
    // ccip 喝 ccie
    //$![截图](../../image_comments/image_03.png)
    //*cc1e
    //$![截图](../../image_comments/image_15.png)
    TIM4->CCER |= TIM_CCER_CC1E;
    //*cc1p
    //$![截图](../../image_comments/image_16.png)
    TIM4->CCER &= ~TIM_CCER_CC1P; // 上升沿

    //! 配置通道二
    // 工作模式
    TIM4->CCMR1 &= ~TIM_CCMR1_CC2S_0;
    TIM4->CCMR1 |= TIM_CCMR1_CC2S_1;
    // *iC1F(采用无虑波)
    //$![截图](../../image_comments/image_01.png)
    //*预分频器 （采用 无预分频）
    //$![截图](../../image_comments/image_02.png)

    // 下降沿
    TIM4->CCER |= TIM_CCER_CC2E;
    TIM4->CCER |= TIM_CCER_CC2P;

    // 开启通道
    TIM4->CCER |= TIM_CCER_CC1E;
    TIM4->CCER |= TIM_CCER_CC2E;
}

void TIM4_Start(void)
{
    TIM4->CR1 |= TIM_CR1_CEN;
}
void TIM4_Stop(void)
{
    TIM4->CR1 &= ~TIM_CR1_CEN;
}

double TIM4_GetFreq(void)
{
    return 1000000.0 / TIM4->CCR1;
}
double TIM4_GetCycle(void)
{
    return TIM4->CCR1 / 1000.0;
}
double TIM4_GetDuty(void)
{
    return 100.0 * TIM4->CCR2 / TIM4->CCR1;
}
