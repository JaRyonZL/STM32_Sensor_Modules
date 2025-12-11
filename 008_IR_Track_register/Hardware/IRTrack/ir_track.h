#ifndef __IR_TRACK_H
#define __IR_TRACK_H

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
#define WHITE   (1)
#define BLACK   (0)

void IR_Track_Init(void);
uint8_t IR_Track_Detect(void);

#endif 
/*** (C) COPYRIGHT 2025 END OF FILE ***/
