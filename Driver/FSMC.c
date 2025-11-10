#include "FSMC.h"

void FSMC_GPIO_INIT(void)
{
    // 开启时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPDEN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPEEN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPFEN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPGEN;
    // 配置引脚
    // 工作模式:输出
    // 配置：复用推挽输出
    // MODE 11， cnf ： 10

    // 地址线
    // A0 -A5 :PF0-PF5
    GPIOF->CRL |= GPIO_CRL_MODE0;
    GPIOF->CRL |= GPIO_CRL_CNF0_1;
    GPIOF->CRL &= ~GPIO_CRL_CNF0_0;
    GPIOF->CRL |= GPIO_CRL_MODE1;
    GPIOF->CRL |= GPIO_CRL_CNF1_1;
    GPIOF->CRL &= ~GPIO_CRL_CNF1_0;
    GPIOF->CRL |= GPIO_CRL_MODE2;
    GPIOF->CRL |= GPIO_CRL_CNF2_1;
    GPIOF->CRL &= ~GPIO_CRL_CNF2_0;
    GPIOF->CRL |= GPIO_CRL_MODE3;
    GPIOF->CRL |= GPIO_CRL_CNF3_1;
    GPIOF->CRL &= ~GPIO_CRL_CNF3_0;
    GPIOF->CRL |= GPIO_CRL_MODE4;
    GPIOF->CRL |= GPIO_CRL_CNF4_1;
    GPIOF->CRL &= ~GPIO_CRL_CNF4_0;
    GPIOF->CRL |= GPIO_CRL_MODE5;
    GPIOF->CRL |= GPIO_CRL_CNF5_1;
    GPIOF->CRL &= ~GPIO_CRL_CNF5_0;

    // A6-A9:PF12-PF15

    GPIOF->CRH |= GPIO_CRH_MODE12;
    GPIOF->CRH |= GPIO_CRH_CNF12_1;
    GPIOF->CRH &= ~GPIO_CRH_CNF12_0;

    GPIOF->CRH |= GPIO_CRH_MODE13;
    GPIOF->CRH |= GPIO_CRH_CNF13_1;
    GPIOF->CRH &= ~GPIO_CRH_CNF13_0;

    GPIOF->CRH |= GPIO_CRH_MODE14;
    GPIOF->CRH |= GPIO_CRH_CNF14_1;
    GPIOF->CRH &= ~GPIO_CRH_CNF14_0;

    GPIOF->CRH |= GPIO_CRH_MODE15;
    GPIOF->CRH |= GPIO_CRH_CNF15_1;
    GPIOF->CRH &= ~GPIO_CRH_CNF15_0;
    // A10-A15:PG0-PG5
    GPIOG->CRL |= GPIO_CRL_MODE0;
    GPIOG->CRL |= GPIO_CRL_CNF0_1;
    GPIOG->CRL &= ~GPIO_CRL_CNF0_0;

    GPIOG->CRL |= GPIO_CRL_MODE1;
    GPIOG->CRL |= GPIO_CRL_CNF1_1;
    GPIOG->CRL &= ~GPIO_CRL_CNF1_0;

    GPIOG->CRL |= GPIO_CRL_MODE2;
    GPIOG->CRL |= GPIO_CRL_CNF2_1;
    GPIOG->CRL &= ~GPIO_CRL_CNF2_0;

    GPIOG->CRL |= GPIO_CRL_MODE3;
    GPIOG->CRL |= GPIO_CRL_CNF3_1;
    GPIOG->CRL &= ~GPIO_CRL_CNF3_0;

    GPIOG->CRL |= GPIO_CRL_MODE4;
    GPIOG->CRL |= GPIO_CRL_CNF4_1;
    GPIOG->CRL &= ~GPIO_CRL_CNF4_0;

    GPIOG->CRL |= GPIO_CRL_MODE5;
    GPIOG->CRL |= GPIO_CRL_CNF5_1;
    GPIOG->CRL &= ~GPIO_CRL_CNF5_0;
    // A16-A18:PD11-PD13
    GPIOD->CRH |= GPIO_CRH_MODE11;
    GPIOD->CRH |= GPIO_CRH_CNF11_1;
    GPIOD->CRH &= ~GPIO_CRH_CNF11_0;

    GPIOD->CRH |= GPIO_CRH_MODE12;
    GPIOD->CRH |= GPIO_CRH_CNF12_1;
    GPIOD->CRH &= ~GPIO_CRH_CNF12_0;

    GPIOD->CRH |= GPIO_CRH_MODE13;
    GPIOD->CRH |= GPIO_CRH_CNF13_1;
    GPIOD->CRH &= ~GPIO_CRH_CNF13_0;
    // 数据线
    // D0-D1:PD14-PD15
    GPIOD->CRH |= GPIO_CRH_MODE14;
    GPIOD->CRH |= GPIO_CRH_CNF14_1;
    GPIOD->CRH &= ~GPIO_CRH_CNF14_0;

    GPIOD->CRH |= GPIO_CRH_MODE15;
    GPIOD->CRH |= GPIO_CRH_CNF15_1;
    GPIOD->CRH &= ~GPIO_CRH_CNF15_0;
    // D2-D3:PD0-PD1
    GPIOD->CRL |= GPIO_CRL_MODE0;
    GPIOD->CRL |= GPIO_CRL_CNF0_1;
    GPIOD->CRL &= ~GPIO_CRL_CNF0_0;

    GPIOD->CRL |= GPIO_CRL_MODE1;
    GPIOD->CRL |= GPIO_CRL_CNF1_1;
    GPIOD->CRL &= ~GPIO_CRL_CNF1_0;
    // D4-D12:PE7-PE15
    GPIOE->CRL |= GPIO_CRL_MODE7;
    GPIOE->CRL |= GPIO_CRL_CNF7_1;
    GPIOE->CRL &= ~GPIO_CRL_CNF7_0;

    GPIOE->CRH |= GPIO_CRH_MODE8;
    GPIOE->CRH |= GPIO_CRH_CNF8_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF8_0;

    GPIOE->CRH |= GPIO_CRH_MODE9;
    GPIOE->CRH |= GPIO_CRH_CNF9_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF9_0;

    GPIOE->CRH |= GPIO_CRH_MODE10;
    GPIOE->CRH |= GPIO_CRH_CNF10_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF10_0;

    GPIOE->CRH |= GPIO_CRH_MODE11;
    GPIOE->CRH |= GPIO_CRH_CNF11_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF11_0;

    GPIOE->CRH |= GPIO_CRH_MODE12;
    GPIOE->CRH |= GPIO_CRH_CNF12_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF12_0;

    GPIOE->CRH |= GPIO_CRH_MODE13;
    GPIOE->CRH |= GPIO_CRH_CNF13_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF13_0;

    GPIOE->CRH |= GPIO_CRH_MODE14;
    GPIOE->CRH |= GPIO_CRH_CNF14_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF14_0;

    GPIOE->CRH |= GPIO_CRH_MODE15;
    GPIOE->CRH |= GPIO_CRH_CNF15_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF15_0;
    // D13-D15:PD8-PD10
    GPIOD->CRH |= GPIO_CRH_MODE8;
    GPIOD->CRH |= GPIO_CRH_CNF8_1;
    GPIOD->CRH &= ~GPIO_CRH_CNF8_0;

    GPIOD->CRH |= GPIO_CRH_MODE9;
    GPIOD->CRH |= GPIO_CRH_CNF9_1;
    GPIOD->CRH &= ~GPIO_CRH_CNF9_0;

    GPIOD->CRH |= GPIO_CRH_MODE10;
    GPIOD->CRH |= GPIO_CRH_CNF10_1;
    GPIOD->CRH &= ~GPIO_CRH_CNF10_0;

    // NWE,NOE
    // PD5,PD4
    GPIOD->CRL |= GPIO_CRL_MODE4;
    GPIOD->CRL |= GPIO_CRL_CNF4_1;
    GPIOD->CRL &= ~GPIO_CRL_CNF4_0;

    GPIOD->CRL |= GPIO_CRL_MODE5;
    GPIOD->CRL |= GPIO_CRL_CNF5_1;
    GPIOD->CRL &= ~GPIO_CRL_CNF5_0;
    // NBL1,NBL0
    // PE1 ,PE0
    GPIOE->CRL |= GPIO_CRL_MODE0;
    GPIOE->CRL |= GPIO_CRL_CNF0_1;
    GPIOE->CRL &= ~GPIO_CRL_CNF0_0;

    GPIOE->CRL |= GPIO_CRL_MODE1;
    GPIOE->CRL |= GPIO_CRL_CNF1_1;
    GPIOE->CRL &= ~GPIO_CRL_CNF1_0;
    // NE3
    // PG10
    GPIOG->CRH |= GPIO_CRH_MODE10;
    GPIOG->CRH |= GPIO_CRH_CNF10_1;
    GPIOG->CRH &= ~GPIO_CRH_CNF10_0;
}
void FSMC_Register_Init(void)
{
    // 开启时钟
    RCC->AHBENR |= RCC_AHBENR_FSMCEN;
    // BCR BTR
    // 0    1   1
    // 2    3   2
    // 4    5   3
    // 6    7   4
    //$![截图](../image_comments/image_59.png)
    FSMC_Bank1->BTCR[4] |= FSMC_BCR3_WREN;
    // 写使能位
    // 闪存访问使能FACCEN$![截图](../image_comments/FACCEN_01.png)（扩展的不是闪存）
    FSMC_Bank1->BTCR[4] &= ~FSMC_BCR3_FACCEN;
    // MWID$![截图](../image_comments/image_60.png)（宽度）
    FSMC_Bank1->BTCR[4] |= FSMC_BCR3_MWID_0;
    FSMC_Bank1->BTCR[4] &= ~FSMC_BCR3_MWID_1;

    // MTYP$![截图](../image_comments/MTYP_01.png)(存储器类型)
    FSMC_Bank1->BTCR[4] &= ~FSMC_BCR3_MTYP;

    // MUXEN$![截图](../image_comments/MUXEN_01.png)(地址数据复用使能位)
    FSMC_Bank1->BTCR[4] &= ~FSMC_BCR3_MUXEN;

    // MBKEN$![截图](../image_comments/image_61.png) (块使能位)（bank）
    FSMC_Bank1->BTCR[4] |= FSMC_BCR3_MBKEN;
    // 时序寄存器BTR
    //$![截图](../image_comments/image_62.png)

    // DATAST$![截图](../image_comments/image_63.png)
    FSMC_Bank1->BTCR[5] &= ~FSMC_BTR3_ADDSET;
    // ADDSET$![截图](../image_comments/image_64.png)
    FSMC_Bank1->BTCR[5] &= ~FSMC_BTR3_DATAST;
    FSMC_Bank1->BTCR[5] |= 71 << 8;
}

void FSMC_Init(void)
{
    // 配置引脚
    FSMC_GPIO_INIT();
    // 配置FSMC寄存器
    FSMC_Register_Init();
}
void FSMC_GPIO_LCD_INIT(void)
{
    // 开启时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPDEN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPEEN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPFEN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPGEN;
    // 配置引脚
    // 工作模式:输出
    // 配置：复用推挽输出
    // MODE 11， cnf ： 10

    // 地址线

    // A10
    GPIOG->CRL |= GPIO_CRL_MODE0;
    GPIOG->CRL |= GPIO_CRL_CNF0_1;
    GPIOG->CRL &= ~GPIO_CRL_CNF0_0;


    // 数据线
    // D0-D1:PD14-PD15
    GPIOD->CRH |= GPIO_CRH_MODE14;
    GPIOD->CRH |= GPIO_CRH_CNF14_1;
    GPIOD->CRH &= ~GPIO_CRH_CNF14_0;

    GPIOD->CRH |= GPIO_CRH_MODE15;
    GPIOD->CRH |= GPIO_CRH_CNF15_1;
    GPIOD->CRH &= ~GPIO_CRH_CNF15_0;
    // D2-D3:PD0-PD1
    GPIOD->CRL |= GPIO_CRL_MODE0;
    GPIOD->CRL |= GPIO_CRL_CNF0_1;
    GPIOD->CRL &= ~GPIO_CRL_CNF0_0;

    GPIOD->CRL |= GPIO_CRL_MODE1;
    GPIOD->CRL |= GPIO_CRL_CNF1_1;
    GPIOD->CRL &= ~GPIO_CRL_CNF1_0;
    // D4-D12:PE7-PE15
    GPIOE->CRL |= GPIO_CRL_MODE7;
    GPIOE->CRL |= GPIO_CRL_CNF7_1;
    GPIOE->CRL &= ~GPIO_CRL_CNF7_0;

    GPIOE->CRH |= GPIO_CRH_MODE8;
    GPIOE->CRH |= GPIO_CRH_CNF8_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF8_0;

    GPIOE->CRH |= GPIO_CRH_MODE9;
    GPIOE->CRH |= GPIO_CRH_CNF9_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF9_0;

    GPIOE->CRH |= GPIO_CRH_MODE10;
    GPIOE->CRH |= GPIO_CRH_CNF10_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF10_0;

    GPIOE->CRH |= GPIO_CRH_MODE11;
    GPIOE->CRH |= GPIO_CRH_CNF11_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF11_0;

    GPIOE->CRH |= GPIO_CRH_MODE12;
    GPIOE->CRH |= GPIO_CRH_CNF12_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF12_0;

    GPIOE->CRH |= GPIO_CRH_MODE13;
    GPIOE->CRH |= GPIO_CRH_CNF13_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF13_0;

    GPIOE->CRH |= GPIO_CRH_MODE14;
    GPIOE->CRH |= GPIO_CRH_CNF14_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF14_0;

    GPIOE->CRH |= GPIO_CRH_MODE15;
    GPIOE->CRH |= GPIO_CRH_CNF15_1;
    GPIOE->CRH &= ~GPIO_CRH_CNF15_0;
    // D13-D15:PD8-PD10
    GPIOD->CRH |= GPIO_CRH_MODE8;
    GPIOD->CRH |= GPIO_CRH_CNF8_1;
    GPIOD->CRH &= ~GPIO_CRH_CNF8_0;

    GPIOD->CRH |= GPIO_CRH_MODE9;
    GPIOD->CRH |= GPIO_CRH_CNF9_1;
    GPIOD->CRH &= ~GPIO_CRH_CNF9_0;

    GPIOD->CRH |= GPIO_CRH_MODE10;
    GPIOD->CRH |= GPIO_CRH_CNF10_1;
    GPIOD->CRH &= ~GPIO_CRH_CNF10_0;

    // NWE,NOE
    // PD5,PD4
    GPIOD->CRL |= GPIO_CRL_MODE4;
    GPIOD->CRL |= GPIO_CRL_CNF4_1;
    GPIOD->CRL &= ~GPIO_CRL_CNF4_0;

    GPIOD->CRL |= GPIO_CRL_MODE5;
    GPIOD->CRL |= GPIO_CRL_CNF5_1;
    GPIOD->CRL &= ~GPIO_CRL_CNF5_0;

    // NE4
    // PG12
    GPIOG->CRH |= GPIO_CRH_MODE12;
    GPIOG->CRH |= GPIO_CRH_CNF12_1;
    GPIOG->CRH &= ~GPIO_CRH_CNF12_0;

    //! PB0 BG(通用)
    GPIOB->CRL |= GPIO_CRL_MODE0;
    GPIOB->CRL &= ~GPIO_CRL_CNF0_1;
    GPIOB->CRL &= ~GPIO_CRL_CNF0_0;

    //! RET（通用）
    GPIOG->CRH |= GPIO_CRH_MODE15;
    GPIOG->CRH &= ~GPIO_CRH_CNF15_1;
    GPIOG->CRH &= ~GPIO_CRH_CNF15_0;
}

void FSMC_Register_LCD_Init(void)
{
    // 开启时钟
    RCC->AHBENR |= RCC_AHBENR_FSMCEN;
    // BCR BTR
    // 0    1   1
    // 2    3   2
    // 4    5   3
    // 6    7   4
    //$![截图](../image_comments/image_59.png)
    FSMC_Bank1->BTCR[6] |= FSMC_BCR4_WREN;
    // 写使能位
    // 闪存访问使能FACCEN$![截图](../image_comments/FACCEN_01.png)（扩展的不是闪存）
    FSMC_Bank1->BTCR[6] &= ~FSMC_BCR4_FACCEN;
    // MWID$![截图](../image_comments/image_60.png)（宽度）
    FSMC_Bank1->BTCR[6] |= FSMC_BCR4_MWID_0;
    FSMC_Bank1->BTCR[6] &= ~FSMC_BCR4_MWID_1;

    // MTYP$![截图](../image_comments/MTYP_01.png)(存储器类型)
    FSMC_Bank1->BTCR[6] &= ~FSMC_BCR4_MTYP;

    // MUXEN$![截图](../image_comments/MUXEN_01.png)(地址数据复用使能位)
    FSMC_Bank1->BTCR[6] &= ~FSMC_BCR4_MUXEN;

    // MBKEN$![截图](../image_comments/image_61.png) (块使能位)（bank）
    FSMC_Bank1->BTCR[6] |= FSMC_BCR4_MBKEN;
    // 时序寄存器BTR
    //$![截图](../image_comments/image_62.png)

    // DATAST$![截图](../image_comments/image_63.png)
    FSMC_Bank1->BTCR[7] &= ~FSMC_BTR4_ADDSET;
    // ADDSET$![截图](../image_comments/image_64.png)
    FSMC_Bank1->BTCR[7] &= ~FSMC_BTR4_DATAST;
    FSMC_Bank1->BTCR[7] |= 71 << 8;
}

void FSMC_LCD_Init(void)
{
    // 配置引脚
    FSMC_GPIO_LCD_INIT();
    // 配置FSMC寄存器
    FSMC_Register_LCD_Init();
}
