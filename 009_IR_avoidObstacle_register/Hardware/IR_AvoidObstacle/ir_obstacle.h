#ifndef __IR_OBSTACLE_H
#define __IR_OBSTACLE_H

#include "stm32f10x.h"

/**
 * 引脚接线
 * 
 * VCC  --->  3.3/5V
 * GND  --->  GND
 * OUT  --->  PA0
 * 
*/

// 宏定义
#define IS_OBSTACLE     (1)
#define NOT_OBSTACLE    (0)

void IR_Obstacle_Init(void);
uint8_t IR_Obstacle_Detect(void);

#endif 
/*** (C) COPYRIGHT 2025 END OF FILE ***/
