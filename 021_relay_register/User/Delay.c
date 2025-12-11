/*
 * @Descripttion: 
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-25 23:09:53
 */
#include "Delay.h"

// 延时函数 微秒为单位 利用系统的嘀嗒定时器 系统CPU频率 72MHz 一次嘀嗒 1/72 us
void Delay_us(uint16_t us)
{
	uint32_t currentTimes = Systick_GetTick();

	while (Systick_GetTick() - currentTimes < us)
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

