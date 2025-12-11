#ifndef __TIM2_H
#define __TIM2_H

#include "stm32f10x.h"
#include "mpu6050.h"

void TIM2_Init(void);
uint32_t TIM2_GetTick(void);

#endif
