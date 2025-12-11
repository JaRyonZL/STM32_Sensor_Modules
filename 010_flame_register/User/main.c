/*
 * @Descripttion: 火焰传感器测试
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-28 12:19:43
 */
#include "stm32f10x.h"
#include "Systick.h"
#include "oled.h"
#include "flame.h"
#include "LED.h"
#include "adc.h"

int main(void)
{
	uint32_t waitTimes = 0;
	char *str = "Normal";
	double FlameIntensity = 0, flameRes = 0.0;
	uint8_t count = 0;

	// 初始化
	Systick_Init();
	LED_Init();
	OLED_Init();
	OLED_ClearAll();
	ADC1_Init();
	Flame_Init();
	ADC1_StartConvert();

	waitTimes = Systick_GetTick();
	while(1)
	{	
		if (Systick_GetTick() - waitTimes >= 10000)
		{
			if (Flame_Detect() == 0)
			{
				str = "Fire!!";
				LED_On(LED1);
			}
			else
			{
				str = "Normal";
				LED_Off(LED1);
			}

			// 提高精度 算10次均值
			FlameIntensity += (3.3 - ADC1_GetVol()) * 100 / 3.3;
			count++;
			if (count >= 10)
			{
				flameRes = FlameIntensity / count;
				count = 0;
				FlameIntensity = 0;
			}

			waitTimes = Systick_GetTick();
		}
		
		OLED_ShowString(39, 27, str, 8);
		OLED_ShowString(25, 45, "FI:", 8);
		OLED_ShowFloat(53, 45, flameRes, 3, 1, 8);

		OLED_Update();
	}
}
