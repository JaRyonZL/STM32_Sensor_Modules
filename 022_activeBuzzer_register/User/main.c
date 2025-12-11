/*
 * @Descripttion: 有源蜂鸣器测试
 * @Author: JaRyon
 * @version:
 * @Date: 2025-11-05 12:31:07
 */
#include "stm32f10x.h"
#include "tim4.h"
#include "Delay.h"

// 定义频率和音乐选择变量
uint8_t FreqSelect, MusicSelect;

int main(void)
{
	// 1. 初始化
	Systick_Init();
	TIM4_Init();
	BUZZER_Init();

	// 2. 保持状态
	while (1)
	{
		// 音乐数组不为空
		if (Music2[MusicSelect] != 0xFF)
		{
			// 获取当前音乐对应频率
			FreqSelect = Music2[MusicSelect];
			// 音乐数组索引加1
			MusicSelect++;
			// 频率播放时长
			Delay_ms(SPEED / 4 * Music2[MusicSelect]);
			MusicSelect++;

			// 停止重开计数，防止连续相同音符之间没有停顿感
			TIM4->CR1 &= ~TIM_CR1_CEN;
			Delay_ms(5);
			TIM4->CR1 |= TIM_CR1_CEN;
		}
		else
		{
			TIM4->CR1 &= ~TIM_CR1_CEN;
			Delay_ms(1000);
			MusicSelect = 0; // 重置
			TIM4->CR1 |= TIM_CR1_CEN;
		}
	}
}
