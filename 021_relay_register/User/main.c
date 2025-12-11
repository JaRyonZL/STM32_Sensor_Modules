/**
 * @Descripttion: 5V低电平触发继电器测试程序
 * @Author: JaRyon
 * @version:
 * @Date: 2025-11-04 16:40:40
 */

#include "stm32f10x.h"
#include <string.h>
#include "Systick.h"
#include "oled.h"
#include "LED.h"
#include "relay.h"

int main(void)
{
	char *str = "OFF";

	// 初始化
	Systick_Init();
	OLED_Init();
	OLED_ClearAll();
	Relay_Init();

	while (1)
	{
		OLED_ClearAll();
		Relay_On();
		str = "ON";
		OLED_ShowString(63 - 8 * strlen(str) / 2, 27, str, 8);
		OLED_Update();
		Delay_ms(1000);

		OLED_ClearAll();
		Relay_Off();
		str = "OFF";
		OLED_ShowString(63 - 8 * strlen(str) / 2, 27, str, 8);
		OLED_Update();
		Delay_ms(1000);
	}
}
