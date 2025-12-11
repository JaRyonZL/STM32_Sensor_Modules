/*
 * @Descripttion: 土壤湿度传感器驱动文件(.h)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-03 8:22:12
 */
#ifndef __SOILHUM_H
#define __SOILHUM_H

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

void SoilHum_Init(void);
uint8_t SoilHum_Detect(void);

#endif 
/*** (C) COPYRIGHT 2025 END OF FILE ***/
