/*
 * @Descripttion: 延时函数工具
 * @Author: JaRyon
 * @version: v1.0
 * @Date: 2025-10-09 11:33:28
 */
#include "Delay.h"

// 延时函数 微秒为单位 
void Delay_us(uint16_t us)
{
	// 1. 装载一个计数值 1us 72次
	SysTick->LOAD = 72 * us;
	// 2. 清零计数器
	SysTick->VAL = 0;
	// 3. 配置系统定时器
	SysTick->CTRL &= ~SysTick_CTRL_TICKINT;
	SysTick->CTRL |= SysTick_CTRL_CLKSOURCE;
	SysTick->CTRL |= SysTick_CTRL_ENABLE;
	// 4. 等待计数值溢出
	while((SysTick->CTRL & SysTick_CTRL_COUNTFLAG) == 0);
	// 5. 关闭定时器
	SysTick->CTRL &= ~SysTick_CTRL_ENABLE;  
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

