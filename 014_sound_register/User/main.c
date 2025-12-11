/*
 * @Descripttion: 声音传感器测试
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-28 12:19:43
 */
#include "stm32f10x.h"
#include "Systick.h"
#include "oled.h"
#include "voice.h"
#include "LED.h"

int main(void)
{
	uint32_t waitTimes = 0;
	char *str = "Normal";

	// 初始化
	Systick_Init();
	LED_Init();
	OLED_Init();
	OLED_ClearAll();
	Voice_Init();

	waitTimes = Systick_GetTick();
	while(1)
	{	
		if (Systick_GetTick() - waitTimes >= 10000)
		{
			if (Voice_Detect()) // 高声-1
			{
				str = "Noise!";
				LED_On(LED1);
			}
			else
			{
				str = "Normal";
				LED_Off(LED1);
			}

			waitTimes = Systick_GetTick();
		}
		
		OLED_ShowString(39, 27, str, 8);

		OLED_Update();
	}
}
