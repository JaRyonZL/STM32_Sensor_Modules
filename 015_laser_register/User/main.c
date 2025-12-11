#include "stm32f10x.h"
#include "LED.h"
#include "laser.h"
#include "Systick.h"

#define MS_CNT 1000		   // us->ms
#define DELAY 500 * MS_CNT // ms

int main(void)
{
	uint32_t waitTimes = 0;
	uint32_t delayTime = DELAY;
	uint8_t count = 0;

	// 初始化
	Systick_Init();
	LED_Init();
	Laser_Init();

	waitTimes = Systick_GetTick();
	while (1)
	{
		if (Systick_GetTick() - waitTimes >= delayTime)
		{
			waitTimes = Systick_GetTick(); // 重置相对计数值
			count %= 10;

			if (count % 2 != 0)
			{
				Laser_On();
				LED_On(LED1);
			}
			else
			{
				Laser_Off();
				LED_Off(LED1);
			}
			count++;
		}
	}
}
