#include "LED.h"

// LED初始化
void LED_Init(void)
{
    // 1. 开启时钟
	RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	
	// 2. 配置GPIO工作模式	
	GPIOC->CRH &= ~GPIO_CRH_CNF13;
	GPIOC->CRH |= GPIO_CRH_MODE13;
	GPIOA->CRL &= ~GPIO_CRL_CNF0;
	GPIOA->CRL |= GPIO_CRL_MODE0;
	
	// 3. 设置PA0、PA1、PA8默认高电平
	GPIOC->ODR |= LED1;  
	GPIOA->ODR |= LED2;  	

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

// 打开一组LED灯
void LED_OnAll(uint16_t leds[], uint8_t size)
{
    for (uint8_t i = 0; i < size; i++)
    {
        LED_On(leds[i]);
    }
    
}

// 关闭一组LED灯
void LED_OffAll(uint16_t leds[], uint8_t size)
{
    for (uint8_t i = 0; i < size; i++)
    {
        LED_Off(leds[i]);
    }
    
}

// 翻转指定LED状态
void LED_Toggle(uint16_t led)
{
    // 读取对应端口IDR的值来判断LED状态
    if ((GPIOA->IDR & led) == 0)
    {
        LED_Off(led);
    }
    else
    {
        LED_On(led);
    }
    
}
