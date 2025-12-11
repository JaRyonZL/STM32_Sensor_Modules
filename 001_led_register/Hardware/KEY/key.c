#include "key.h"
#include "led.h"
#include "delay.h"

void Key_Init(void)
{
    // 1. 开启GPIOB和AFIO时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;   // 使能GPIOB时钟
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;   // 使能AFIO时钟

    // ===== PB10、PB11：上拉输入（按下为低电平） =====
    GPIOB->CRH &= ~(GPIO_CRH_MODE10 | GPIO_CRH_CNF10 | GPIO_CRH_MODE11 | GPIO_CRH_CNF11);
    GPIOB->CRH |= (GPIO_CRH_CNF10_1 | GPIO_CRH_CNF11_1);  // 上/下拉输入
    GPIOB->ODR |= (1 << 10) | (1 << 11);                  // 上拉（默认高电平）

    // ===== PB12、PB15：下拉输入（按下为高电平） =====
    GPIOB->CRH &= ~(GPIO_CRH_MODE12 | GPIO_CRH_CNF12 | GPIO_CRH_MODE15 | GPIO_CRH_CNF15);
    GPIOB->CRH |= (GPIO_CRH_CNF12_1 | GPIO_CRH_CNF15_1);  // 上/下拉输入
    GPIOB->ODR &= ~((1 << 12) | (1 << 15));               // 下拉（默认低电平）

    // ===== EXTI 映射 =====
    AFIO->EXTICR[2] &= ~(AFIO_EXTICR3_EXTI10 | AFIO_EXTICR3_EXTI11);  // 清除EXTI10~11映射
    AFIO->EXTICR[2] |= (AFIO_EXTICR3_EXTI10_PB | AFIO_EXTICR3_EXTI11_PB);

    AFIO->EXTICR[3] &= ~(AFIO_EXTICR4_EXTI12 | AFIO_EXTICR4_EXTI15);  // 清除EXTI12~15映射
    AFIO->EXTICR[3] |= (AFIO_EXTICR4_EXTI12_PB | AFIO_EXTICR4_EXTI15_PB);

    // ===== 触发方式配置 =====
    // PB10、PB11：下降沿触发
    EXTI->IMR  |= (1 << 10) | (1 << 11);
    EXTI->FTSR |= (1 << 10) | (1 << 11);
    EXTI->RTSR &= ~((1 << 10) | (1 << 11));

    // PB12、PB15：上升沿触发
    EXTI->IMR  |= (1 << 12) | (1 << 15);
    EXTI->RTSR |= (1 << 12) | (1 << 15);
    EXTI->FTSR &= ~((1 << 12) | (1 << 15));

    // ===== NVIC 配置 =====
    NVIC_SetPriorityGrouping(3);
    NVIC_SetPriority(EXTI15_10_IRQn, 3);
    NVIC_EnableIRQ(EXTI15_10_IRQn);
}

// ===== EXTI10–15 共用中断服务函数 =====
void EXTI15_10_IRQHandler(void)
{
    // --- PB10 ---
    if (EXTI->PR & (1 << 10))
    {
        EXTI->PR |= (1 << 10);  // 清除中断标志
        Delay_ms(10);
        if ((GPIOB->IDR & (1 << 10)) == 0)  // 按下为低电平
            LED_Toggle(LED1);
    }

    // --- PB11 ---
    if (EXTI->PR & (1 << 11))
    {
        EXTI->PR |= (1 << 11);
        Delay_ms(10);
        if ((GPIOB->IDR & (1 << 11)) == 0)
            LED_Toggle(LED2);
    }

    // --- PB12 ---
    if (EXTI->PR & (1 << 12))
    {
        EXTI->PR |= (1 << 12);
        Delay_ms(10);
        if ((GPIOB->IDR & (1 << 12)) != 0)  // 按下为高电平
        {
		
		}    
    }

    // --- PB15 ---
    if (EXTI->PR & (1 << 15))
    {
        EXTI->PR |= (1 << 15);
        Delay_ms(10);
        if ((GPIOB->IDR & (1 << 15)) != 0)  // 按下为高电平
        {
		
		}
    }
}
