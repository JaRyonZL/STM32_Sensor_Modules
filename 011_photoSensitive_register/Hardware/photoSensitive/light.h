#ifndef __LIGHT_H
#define __LIGHT_H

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

void Light_Init(void);
uint8_t Light_Detect(void);

#endif 
/*** (C) COPYRIGHT 2025 END OF FILE ***/
