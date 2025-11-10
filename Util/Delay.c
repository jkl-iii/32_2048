#include "Delay.h"
#include "stdint.h"
#include "stm32f10x.h"

// 时钟周期 1S/72MHZ=1/72us
// 机器周期 一个机器周期等于12时钟周期 或者6个时钟周期

// 指令周期 单机器指令周期 双机器指令周期 四机器指令周期
//         以单机器指令周期 ：执行一条指令需要 1/6us
//    500ms  需要执行500000*6us=3000000个指令
//    500ms 以一个机器周期只需要一个时钟周期，需要执行 500000/(1/72)=36000000

void Delay_500ms(void)
{
    uint32_t i, j, k;
    // for (i = 0; i < 18000000; i++)
    // {
    // }
    for (i = 0; i < 300; i++)
    {
        for (j = 0; j < 3; j++)
        {
            for (k = 0; k < 50; k++)
            {
            }
        }
    }
}
void SysTick_Delay_us(uint16_t us)
{

    //时钟频率: 72MHz/s  == 72Hz/us
    //时钟周期: (1/72)us
    //1us计数个数: 72 

    //SysTick重装载值(从哪个数进行倒计数)
    //重装载值: 72 * us 
    //SysTick重装载数值寄存器是一个24位的寄存器，24位都用来表示重装载值
    //定时器重装值
    SysTick->LOAD = 72 * us;


    //SysTick控制及状态寄存器
    //SysTick时钟源: 1=内核时钟(FCLK)
    SysTick->CTRL |= SysTick_CTRL_CLKSOURCE;

    //SysTick倒计数到0不产生中断
    SysTick->CTRL &= ~SysTick_CTRL_TICKINT;

    //SysTick开启使能
    SysTick->CTRL |= SysTick_CTRL_ENABLE;


    //循环判断是否倒计数到0，如果计数到0则16位会置1
    while( (SysTick->CTRL &  SysTick_CTRL_COUNTFLAG) == 0 );

    //SysTick关闭使能 关闭定时器
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE;

}

/**
 * @brief 延迟指定的ms
 * 
 * @param ms 
 */
void SysTick_Delay_ms(uint16_t ms)
{
    while(ms--)
    {
        SysTick_Delay_us(1000);
    }
}

/**
 * @brief 延迟指定的s
 * 
 * @param s
 */
void SysTick_Delay_s(uint16_t s)
{
    while(s--)
    {
        SysTick_Delay_ms(1000);
    }
}
