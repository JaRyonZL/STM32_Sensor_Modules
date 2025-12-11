/*
 * @Descripttion: 
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-29 11:59:07
 */
#include "stm32f10x.h"
#include "Systick.h"
#include "oled.h"
#include "light.h"
#include "LED.h"
#include "adc.h"

int main(void)
{
	uint32_t waitTimes = 0;
	char *str = "Normal";
	double LightIntensity = 0, LightRes = 0.0;
	uint8_t count = 0;

	// 初始化
	Systick_Init();
	LED_Init();
	OLED_Init();
	OLED_ClearAll();
	Light_Init();
	ADC1_Init();
	ADC1_StartConvert();

	waitTimes = Systick_GetTick();
	while(1)
	{	
		if (Systick_GetTick() - waitTimes >= 5000)
		{
			if (Light_Detect() == 0)
			{
				str = "HLight";
				LED_On(LED1);
			}
			else
			{
				str = "Normal";
				LED_Off(LED1);
			}

			// 提高光强精度 算10次均值
			LightIntensity += (3.3 - ADC1_GetVol()) * 100 / 3.3;
			count++;
			if (count >= 10)
			{
				LightRes = LightIntensity / count;
				count = 0;
				LightIntensity = 0;
			}

			waitTimes = Systick_GetTick();
		}
		
		OLED_ShowString(39, 27, str, 8);
		OLED_ShowString(25, 45, "LI:", 8);
		OLED_ShowFloat(53, 45, LightRes, 3, 1, 8);

		OLED_Update();
	}
}
