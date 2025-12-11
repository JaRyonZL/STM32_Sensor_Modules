/*
 * @Descripttion: 气体烟雾传感器测试程序
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-02 10:19:57
 */
#include "stm32f10x.h"
#include "Systick.h"
#include "oled.h"
#include "mq2.h"
#include "LED.h"
#include "adc.h"

int main(void)
{
	uint32_t waitTimes = 0;
	char *str = "Normal";
	double GasIntensity = 0, GasRes = 0.0;
	uint8_t count = 0;

	// 初始化
	Systick_Init();
	LED_Init();
	OLED_Init();
	OLED_ClearAll();
	ADC1_Init();
	MQ2_Init();
	ADC1_StartConvert();

	waitTimes = Systick_GetTick();
	while(1)
	{	
		if (Systick_GetTick() - waitTimes >= 10000)
		{
			if (MQ2_Detect() == 0)
			{
				str = "ExcStd";
				LED_On(LED1);
			}
			else
			{
				str = "Normal";
				LED_Off(LED1);
			}

			// 提高精度 算10次均值
			GasIntensity += ADC1_GetVol() * 100 / 5.0;
			count++;
			if (count >= 10)
			{
				GasRes = GasIntensity / count;
				count = 0;
				GasIntensity = 0;
			}

			waitTimes = Systick_GetTick();
		}
		
		OLED_ShowString(39, 27, str, 8);
		OLED_ShowString(25, 45, "GI:", 8);
		OLED_ShowFloat(53, 45, GasRes, 3, 1, 8);
		

		OLED_Update();
	}
}
