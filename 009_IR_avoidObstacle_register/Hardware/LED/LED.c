/*
 * @Descripttion: LED驱动文件(.c)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-25 23:10:52
 */
#include "LED.h"

// LED初始化
void LED_Init(void)
{
    // 1. 开启时钟
	RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
	
	// 2. 配置GPIO工作模式	
	GPIOC->CRH &= ~GPIO_CRH_CNF13;
	GPIOC->CRH |= GPIO_CRH_MODE13;
	
	// 3. 设置PC13默认高电平
	GPIOC->ODR |= LED1;     
}

// 点亮指定LED灯
void LED_On(uint16_t led)
{
    GPIOC->ODR &= ~led;
}

// 关闭指定LED灯
void LED_Off(uint16_t led)
{
    GPIOC->ODR |= led;
}
