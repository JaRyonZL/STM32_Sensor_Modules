/*
 * @Descripttion: 气体检测传感器驱动文件(.h)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-02 10:19:57
 */
#ifndef __MQ2_H
#define __MQ2_H

#include "stm32f10x.h"

/**
 * 引脚接线
 * 
 * VCC  --->  5V
 * GND  --->  GND
 * DO   --->  PA0
 * AO   --->  PA1
 * 
*/

void MQ2_Init(void);
uint8_t MQ2_Detect(void);

#endif 
/*** (C) COPYRIGHT 2025 END OF FILE ***/
