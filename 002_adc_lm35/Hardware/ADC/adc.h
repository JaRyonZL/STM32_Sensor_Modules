#ifndef __ADC_H
#define __ADC_H

#include "stm32f10x.h"

// 初始化
void ADC1_Init(void);

// 开启转换
void ADC1_StartConvert(void);

uint16_t ADC1_GetVal(void);

// 输出转换后的模拟电压
double ADC1_GetVol(void);

#endif
