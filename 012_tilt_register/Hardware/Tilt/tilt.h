/*
 * @Descripttion: 倾斜传感器驱动文件(.h)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-29 13:05:16
 */
#ifndef __TILE_H
#define __TILE_H

#include "stm32f10x.h"

/**
 * 引脚接线
 * 
 * VCC  --->  3.3/5V
 * GND  --->  GND
 * DO   --->  PA0
 * 
*/

void Tilt_Init(void);
uint8_t Tilt_Detect(void);

#endif 
/*** (C) COPYRIGHT 2025 END OF FILE ***/
