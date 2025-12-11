#include "key.h"

void Key_Init(void)
{
    // 1. 开启时钟 GPIO时钟和复用功能AFIO的时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPFEN;  // 一个系列的芯片存在不同数量的引脚的芯片，所以要手动开启我们这款芯片类型对应的宏定义才能识别
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

    // 2. GPIO工作模式配置 下拉输入 上下拉在一块，所以要给值使得默认为下拉即低电平给0
    GPIOF->CRH &= ~GPIO_CRH_MODE10;  // mode 00

    GPIOF->CRH |= GPIO_CRH_CNF10_1;  // cnf 10
    GPIOF->CRH &= ~GPIO_CRH_CNF10_0;

    GPIOF->ODR &= ~GPIO_ODR_ODR10;   // 默认下拉

    // 2. AFIO配置引脚复用选择 选PF10 第三个寄存器的EXTI10中PF10 0101
    AFIO->EXTICR[2] |= AFIO_EXTICR3_EXTI10_PF;

    // 3. EXTI配置 边沿检测类型、中断是否屏蔽
    EXTI->RTSR |= EXTI_RTSR_TR10;
    EXTI->IMR |= EXTI_IMR_MR10;

    // 4. NVIC配置 设置优先级的分配模式，给中断单独设置优先级，开启NVIC使能
    NVIC_SetPriorityGrouping(3);  // 全部是抢占优先级
    NVIC_SetPriority(EXTI15_10_IRQn, 3);
    NVIC_EnableIRQ(EXTI15_10_IRQn);

}

// 中断处理程序
void EXTI15_10_IRQHandler()
{
    // 清除挂起状态
    EXTI->PR |= EXTI_PR_PR10;

    // 消抖延时
    Delay_ms(10);

    // 如果还是高电平就翻转LED状态 1则为高电平
    if ((GPIOF->IDR & GPIO_IDR_IDR10) != 0)
    {
        LED_Toggle(LED1);
    }
    
}
