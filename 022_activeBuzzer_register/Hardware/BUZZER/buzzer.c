#include "buzzer.h"

void BUZZER_Init(void)
{
    // 1. 开启时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;

    // 2. 设置工作模式：PB8 通用推挽输出 MODE-11 CNF-00
    GPIOB->CRH |= GPIO_CRH_MODE8;
    GPIOB->CRH &= ~GPIO_CRH_CNF8;

    // 3. 默认输出高电平
    GPIOB->ODR |= GPIO_ODR_ODR8;
}

void BUZZER_Toggle(void)
{
    // 若为低电平则置高
    if((GPIOB->IDR & GPIO_IDR_IDR8) == 0)
    {
        GPIOB->ODR |= GPIO_ODR_ODR8;
    }
    else
    {
        GPIOB->ODR &= ~GPIO_ODR_ODR8;
    }

}
