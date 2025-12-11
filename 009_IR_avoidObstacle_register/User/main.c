/*
 * @Descripttion: 红外避障模块测试代码
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-25 23:10:52
 */
#include "stm32f10x.h"
#include "LED.h"
#include "ir_obstacle.h"

int main(void)
{
	// 初始化
	LED_Init();			// LED
	IR_Obstacle_Init();	// 红外避障

	while(1)
	{		
		// 有障碍LED1点亮
		if (IR_Obstacle_Detect() == IS_OBSTACLE)
			LED_On(LED1);
		else
			LED_Off(LED1);
	}
}
