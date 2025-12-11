/*
 * @Descripttion: 雨水传感器驱动文件(.h)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-03 07:49:56
 */
#ifndef __RAIN_H
#define __RAIN_H

#include "stm32f10x.h"

/**
 * 引脚接线
 * 
 * VCC  --->  3.3/5V
 * GND  --->  GND
 * DO   --->  PA0
 * AO   --->  PA1
 * 
*/

void Rain_Init(void);
uint8_t Rain_Detect(void);

#endif 
/*** (C) COPYRIGHT 2025 END OF FILE ***/
