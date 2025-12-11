#ifndef __DELAY_H
#define __DELAY_H

#include "stm32f10x.h"

void Systick_Init(void);
void Delay_us(uint16_t us);
void Delay_ms(uint16_t ms);
void Delay_s(uint16_t s);
uint32_t GetTick(void);

#endif
