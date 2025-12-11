/*
 * @Descripttion: 雨水传感器测试程序
 * @Author: JaRyon
 * @version:
 * @Date: 2025-11-02 10:19:57
 */
#include "stm32f10x.h"
#include <string.h>
#include "Systick.h"
#include "oled.h"
#include "rain.h"
#include "LED.h"
#include "adc.h"

int main(void)
{
	uint32_t waitTimes = 0;
	char *str = "Normal";
	double RainIntensity = 0, RainRes = 0.0;
	uint8_t count = 0;

	// 初始化
	Systick_Init();
	LED_Init();
	OLED_Init();
	OLED_ClearAll();
	ADC1_Init();
	Rain_Init();
	ADC1_StartConvert();

	waitTimes = Systick_GetTick();
	while (1)
	{
		if (Systick_GetTick() - waitTimes >= 10000)
		{
			if (Rain_Detect() == 0)
			{
				str = "rainDrops";
				LED_On(LED1);
			}
			else
			{
				str = "Normal";
				LED_Off(LED1);
			}

			// 提高精度 算10次均值
			RainIntensity += (3.3 - ADC1_GetVol()) * 100 / 3.3;
			count++;
			if (count >= 10)
			{
				RainRes = RainIntensity / count;
				count = 0;
				RainIntensity = 0;
			}

			waitTimes = Systick_GetTick();
		}

		OLED_ShowString(63 - 8 * strlen(str) / 2, 27, str, 8);
		OLED_ShowString(25, 45, "RI:", 8);
		OLED_ShowFloat(53, 45, RainRes, 3, 1, 8);

		OLED_Update();
	}
}
