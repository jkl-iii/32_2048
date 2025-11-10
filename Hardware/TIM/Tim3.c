#include "TIM3.h"
#include "Delay.h"
/**
 * @brief 初始化TIM3定时器，用于产生PWM信号控制LED亮度
 * @param 无
 * @retval 无
 */
void TIM3_Init(void)
{
    // 开启时钟TIM3 LED
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;

    // 配置引脚
    //  PB0: 复用推挽输出
    //  MODE (工作模式):11 (只有00是输入)  CNF（配置）(推挽在前 ，通用在前):
    //

    GPIOB->CRL |= GPIO_CRL_MODE0;   // PA1设置为输出模式，最大速度50MHz
    GPIOB->CRL |= GPIO_CRL_CNF0_1;  // dd用功能推挽输出
    GPIOB->CRL &= ~GPIO_CRL_CNF0_0; // PA1复用功能推挽输出

    // 配置定时器(发送PWM方波)
    // 配置室几（PSC ARR）  计数器从默认的0开始就行所以不用配置cnt

    // 初始频率为 72000000HZ（一秒钟晶振发送72M个信号）
    // 预想频率为 100HZ（PWM周期为10ms）
    // PWM频率 = 72000000 / ((PSC+1) * (ARR+1)) = 72000000 / (7200 * 100) = 100Hz
    TIM3->PSC = 7199; // 预分频器值，分频到10000Hz
    TIM3->ARR = 99;   // 自动重载值，计数到99(100个周期)
    // 计数方式 默认向上(1是向下)
    TIM3->CR1 &= ~TIM_CR1_DIR; // 向上计数模式

    // //配置中断
    // 配置通道寄存器（配置通道工作模式：PWM输出）
    // 配置通道逻辑（当我们的计数器的值小于比较寄存器的值的时候：输出有效电平）
    TIM3->CCMR2 &= ~TIM_CCMR2_CC3S;   // CC2通道配置为输出
    TIM3->CCMR2 |= TIM_CCMR2_OC3M_2;  // PWM模式1：计数器<CNT时为有效电平
    TIM3->CCMR2 |= TIM_CCMR2_OC3M_1;  // PWM模式1：计数器<CNT时为有效电平
    TIM3->CCMR2 &= ~TIM_CCMR2_OC3M_0; // PWM模式1：计数器<CNT时为有效电平
    // 配置通道逻辑（当前计数器的值小于比较寄存器的值，输出有效电平）

    TIM3->CCR3 = 50;              // 初始占空比为50%
    TIM3->CCER &= ~TIM_CCER_CC3P; // 输出极性：高电平有效
    // 开启通道
    TIM3->CCER |= TIM_CCER_CC3E; // 使能通道3输出
}

/**
 * @brief 设置PWM占空比
 * @param duty 占空比值，范围0-99
 * @retval 无
 */
void TIM3_SetDuty(uint8_t duty)
{
    TIM3->CCR3 = duty;
}

//! lCD胜利姿态
void TIM3_SetDuty1()
{

    TIM3->CCR3 = 100;
    SysTick_Delay_ms(500);
    TIM3->CCR3 = 0;
    SysTick_Delay_ms(500);
    for (int i = 0; i < 75;i++ )
    {
        TIM3->CCR3 = i;
    }
    TIM3->CCR3 = 0;
    SysTick_Delay_ms(500);
    TIM3->CCR3 = 100;
    SysTick_Delay_ms(500);
    TIM3->CCR3 = 0;
    SysTick_Delay_ms(500);
    for (int i = 0; i < 75;i++)
    {
        TIM3->CCR3 = i;
    }
    TIM3->CCR3 = 0;

}

/**
 * @brief 启动TIM3定时器
 * @param 无
 * @retval 无
 */
void TIM3_Start(void)
{
    TIM3->CR1 |= TIM_CR1_CEN;
}

/**
 * @brief 停止TIM3定时器
 * @param 无
 * @retval 无
 */
void TIM3_Stop(void)
{
    TIM3->CR1 &= ~TIM_CR1_CEN;
}

////定时器中断处理函数
