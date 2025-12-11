/*
 * @Descripttion: 5V继电器驱动文件(.h)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-04 16:08:27
 */
#ifndef __RELAY_H
#define __RELAY_H

#include "stm32f10x.h"

/**
 * 继电器引脚接线
 * 
 * VCC  --->  5V
 * GND  --->  GND
 * IN   --->  PA0
 * 
 * 由低电平触发
 */

void Relay_Init(void);
void Relay_On(void);
void Relay_Off(void);

#endif /* __RELAY_H */
/*** (C) COPYRIGHT 2025 END OF FILE ***/
 
