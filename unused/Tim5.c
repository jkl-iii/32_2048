#include "Tim5.h"

/**
 * @brief 初始化TIM5定时器，用于产生PWM信号控制LED亮度
 * @param 无
 * @retval 无
 */
void TIM5_Init(void)
{
    // 开启时钟TIM5 LED
    RCC->APB1ENR |= RCC_APB1ENR_TIM5EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    // 配置引脚
    //  PA1: 复用推挽输出
    //  MODE (工作模式):11 (只有00是输入)  CNF（配置）(推挽在前 ，通用在前):
    //
    GPIOA->CRL |= GPIO_CRL_MODE1;          // PA1设置为输出模式，最大速度50MHz
    GPIOA->CRL |= GPIO_CRL_CNF1_1;         // PA1复用功能推挽输出
    GPIOA->CRL &= ~GPIO_CRL_CNF1_0;        // PA1复用功能推挽输出

    // 配置定时器(发送PWM方波)
    // 配置室几（PSC ARR）  计数器从默认的0开始就行所以不用配置cnt

    // 初始频率为 72000000HZ（一秒钟晶振发送72M个信号）
    // 预想频率为 1000HZ（PWM周期为10ms）
    // PWM频率 = 72000000 / ((PSC+1) * (ARR+1)) = 72000000 / (7200 * 10) = 1000Hz
    TIM5->PSC = 7199;     // 预分频器值，分频到10000Hz
    TIM5->ARR = 99;       // 自动重载值，计数到99(100个周期)
    // 计数方式 默认向上(1是向下)
    TIM5->CR1 &= ~TIM_CR1_DIR;   // 向上计数模式
    
    // //配置中断
    // 配置通道寄存器（配置通道工作模式：PWM输出）
    // 配置通道逻辑（当我们的计数器的值小于比较寄存器的值的时候：输出有效电平）
    TIM5->CCMR1 &= ~TIM_CCMR1_CC2S;      // CC2通道配置为输出
    TIM5->CCMR1 |= TIM_CCMR1_OC2M_2;     // PWM模式1：计数器<CNT时为有效电平
    TIM5->CCMR1 |= TIM_CCMR1_OC2M_1;     // PWM模式1：计数器<CNT时为有效电平
    TIM5->CCMR1 &= ~TIM_CCMR1_OC2M_0;    // PWM模式1：计数器<CNT时为有效电平
    //配置通道逻辑（当前计数器的值小于比较寄存器的值，输出有效电平）
    
    TIM5->CCR2 = 50;                     // 初始占空比为50%
    TIM5->CCER &= ~TIM_CCER_CC2P;        // 输出极性：高电平有效
    // 开启通道
    TIM5->CCER |= TIM_CCER_CC2E;         // 使能通道2输出

}

/**
 * @brief 设置PWM占空比
 * @param duty 占空比值，范围0-99
 * @retval 无
 */
void TIM5_SetDuty(uint8_t duty)
{
        TIM5->CCR2 = duty;
}

/**
 * @brief 启动TIM5定时器
 * @param 无
 * @retval 无
 */
void TIM5_Start(void)
{
    TIM5->CR1 |= TIM_CR1_CEN;
}

/**
 * @brief 停止TIM5定时器
 * @param 无
 * @retval 无
 */
void TIM5_Stop(void)
{
    TIM5->CR1 &= ~TIM_CR1_CEN;
}

////定时器中断处理函数