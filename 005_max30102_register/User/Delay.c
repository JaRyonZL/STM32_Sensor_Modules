/*
 * @Descripttion: 
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-13 19:05:29
 */
#include "Delay.h"

// 计数器
static uint32_t count = 0;

void Systick_Init(void)
{
    // 1. 设置系统时钟 1-AHB 0-AHB/8
    SysTick->CTRL |= SysTick_CTRL_CLKSOURCE;

    // 2. 设置重装载值
    SysTick->LOAD |= 72 - 1;

    // 3. 使能中断
    SysTick->CTRL |= SysTick_CTRL_TICKINT;

    // 4. 开启定时器使能
    SysTick->CTRL |= SysTick_CTRL_ENABLE;
}

void Delay_us(uint16_t us)
{
	uint32_t current_time = GetTick();
	
	while(GetTick()-current_time < us)
	{}
}

void Delay_ms(uint16_t ms)
{
	while(ms--)
	{
		Delay_us(1000);
	}
}

void Delay_s(uint16_t s)
{
	while(s--)
	{
		Delay_ms(1000);
	}
}

uint32_t GetTick(void)
{
	return count;
}

// 中断处理函数
void SysTick_Handler(void)
{
    count++;
}



