/*
 * @Descripttion: 超声波测距测试
 * @Author: JaRyon
 * @version:
 * @Date: 2025-10-25 23:09:53
 */
#include "stm32f10x.h"
#include "Systick.h"
#include "oled.h"
#include "ultrasound.h"

void LED_Init(void);

int main(void)
{
	uint32_t waitTime = 0;
	double distance = 0.0;
	// 初始化
	Systick_Init();
	OLED_Init();
	OLED_ClearAll();
	Ultrasound_Init();
	distance = Ultrasound_GetDist();

	waitTime = Systick_GetTick();
	while (1)
	{
		
		if (Systick_GetTick() - waitTime > 500000)
		{
			distance = Ultrasound_GetDist();
			waitTime = Systick_GetTick();
		}

		OLED_ShowFloat(5, 2, distance, 3, 1, 8);

		OLED_Update();
	}
}
