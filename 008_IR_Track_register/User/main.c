/*
 * @Descripttion: HW-006 V1.3 红外循迹模块测试代码
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-25 23:10:52
 */
#include "stm32f10x.h"
#include "LED.h"
#include "ir_track.h"

int main(void)
{
	// 初始化
	LED_Init();			// LED
	IR_Track_Init();	// IR	

	while(1)
	{		
		if (IR_Track_Detect() == WHITE)
			LED_On(LED1);
		else
			LED_Off(LED1);
	}
}
