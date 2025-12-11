/*
 * @Descripttion: 人体红外感应传感器测试
 * @Author: JaRyon
 * @version:
 * @Date: 2025-11-03 13:39:44
 */
#include "stm32f10x.h"
#include <string.h>
#include "Systick.h"
#include "oled.h"
#include "body_hw.h"
#include "LED.h"

int main(void)
{
	char *str = "Normal";

	// 初始化
	Systick_Init();
	LED_Init();
	OLED_Init();
	
	BodyHW_Init();

	Delay_ms(1000); // 等待传感器稳定
	while (1)
	{
		OLED_ClearAll();

		// 检测环境状态
		if (BodyHW_Detect() == 1)
		{
			str = "appear";
			LED_On(LED1);
		}
		else
		{
			str = "None";
			LED_Off(LED1);
		}

		// 显示环境状态
		OLED_ShowString(63 - 8 * strlen(str) / 2, 27, str, 8);

		
		OLED_Update();
	}
}
