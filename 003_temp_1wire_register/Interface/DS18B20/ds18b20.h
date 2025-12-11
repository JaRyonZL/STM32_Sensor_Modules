/*
 * @Descripttion: DS18B20驱动
 * @Author: JaRyon
 * @version: v1.0
 * @Date: 2025-10-09 11:35:58
 */
#ifndef __DS18B20_H
#define __DS18B20_H

#include "stm32f10x.h"
#include "Delay.h"
#include "onewire.h"
#include "usart.h"

// ROM指令
#define SKIP_ROM 0XCC

// 操作指令
#define READ_SCRATCHPAD 0XBE
#define CONV_T 0x44

#define NO_DETECT   0
#define DETECTED    1

uint8_t DS18B20_StartConvT(float *T);

#endif

