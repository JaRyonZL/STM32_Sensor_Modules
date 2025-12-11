/*
 * @Descripttion: 人体红外感应传感器可重复模式驱动文件(.h) 
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-03 13:39:44
 */
#ifndef __BODY_HW_H
#define __BODY_HW_H

#include "stm32f10x.h"

/**
 * 引脚接线
 * 
 * VCC   --->  5V
 * GND   --->  GND
 * OUT   --->  PA0
 * 
 * 当人体移动时才会检测到使得输出高电平，人静止时不会检测到
 * 
*/

void BodyHW_Init(void);
uint8_t BodyHW_Detect(void);

#endif 
/*** (C) COPYRIGHT 2025 END OF FILE ***/
