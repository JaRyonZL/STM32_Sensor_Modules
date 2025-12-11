/*
 * @Descripttion: MPU6050六轴姿态传感器测试
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-11 19:03:05
 */
#include "stm32f10x.h"
#include "tim2.h"
#include "oled.h"
#include "mpu6050.h"
#include "usart.h"

/**
 * @brief 代码整体结构
 *
 * 软件实现I2C驱动 ---> MPU6050使用I2C驱动实现寄存器配置及读写操作、读取数据操作
 * ---> 主程序调用MPU6050初始化、数据读取 ---> 实现6轴数据获取
 * --->   欧拉角解算   ---> 互补滤波、数据融合
 *
 */


int main(void)
{
	// 初始化
	OLED_Init();
	OLED_ClearAll();
	TIM2_Init();
	MPU6050_Init();
	USART_Init();
	
	// ID显示
	// uint8_t id = MPU6050_GetID();
	// OLED_ShowString(1, 1, "ID:", 6);
	// OLED_ShowDecNum(25, 1, (int)id, 3, 6);

	while (1)
	{
		// OLED_ShowFloat(1, 15, MPU6050_GetAx(), 5, 2, 6);
		// OLED_ShowFloat(1, 30, MPU6050_GetAy(), 5, 2, 6);
		// OLED_ShowFloat(1, 45, MPU6050_GetAz(), 5, 2, 6);
		// OLED_ShowFloat(64, 15, MPU6050_GetGx(), 5, 2, 6);
		// OLED_ShowFloat(64, 30, MPU6050_GetGy(), 5, 2, 6);
		// OLED_ShowFloat(64, 45, MPU6050_GetGz(), 5, 2, 6);

		OLED_ShowString(1,15, "Yaw:", 8);
		OLED_ShowString(1,30, "Pitch:", 8);
		OLED_ShowString(1,45, "Roll:", 8);
		OLED_ShowFloat(50, 15, MPU6050_GetYaw(), 4, 2, 8);
		OLED_ShowFloat(50, 30, MPU6050_GetPitch(), 4, 2, 8);
		OLED_ShowFloat(50, 45, MPU6050_GetRoll(), 4, 2, 8);

		// printf("%f, %f, %f, %f, %f, %f\n", 
		// 	MPU6050_GetGyroYaw(), MPU6050_GetGyroPitch(), MPU6050_GetGyroRoll(), 
		// 	MPU6050_GetAccYaw(), (-1.0f) * MPU6050_GetAccPitch(), MPU6050_GetAccRoll());
		// Delay_ms(20);

		OLED_Update();
	}
}


