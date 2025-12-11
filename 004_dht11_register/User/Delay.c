/*
 * @Descripttion: 
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-10 21:56:32
 */
#include "Delay.h"

// 延时函数 微秒为单位 利用系统的嘀嗒定时器
void Delay_us(uint16_t us)
{
	// 1. 装载一个计数值 1us 嘀嗒72次
	SysTick->LOAD = 72 * us;

	// 2. 清零计数器值
	SysTick->VAL = 0;

	// 3. 配置嘀嗒定时器
	SysTick->CTRL |= 0x05;

	// 4. 等待计数值变为0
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

