/*
 * @Descripttion: 双轴PS2摇杆基础测试demo
 * @Author: JaRyon
 * @version:
 * @Date: 2025-11-07 18:43:01
 */
#include "stm32f10x.h"
#include "Systick.h"
#include "oled.h"
#include "joystick.h"

uint32_t Buffer[2] = {0, 0};
uint8_t SW_State = 1;
char *str = "SW is IDLE";

int main(void)
{
	uint32_t waitTimes = 0;

	// 初始化
	Systick_Init();
	OLED_Init();
	OLED_ClearAll();
	Joystick_Init();
	Joystick_ConvXY();

	waitTimes = Systick_GetTick();
	while (1)
	{
		OLED_ClearAll();
		if (Systick_GetTick() - waitTimes >= 1000)
		{
			Buffer[0] = Joystick_GetX();
			Buffer[1] = Joystick_GetY();

			waitTimes = Systick_GetTick();
		}

		if (Joystick_GetSW() == 1)
		{
			str = "SW is IDLE";
		}
		else
		{
			str = "SW is Pressed";
		}

		OLED_ShowDecNum(20, 27, Buffer[0], 4, 6);
		OLED_ShowDecNum(20 + 6 * 6, 27, Buffer[1], 4, 6);
		OLED_ShowString(2, 50, str, 6);

		OLED_Update();
	}
}
