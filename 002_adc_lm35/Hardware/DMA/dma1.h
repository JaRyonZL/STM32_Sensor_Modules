#ifndef __DMA1_H
#define __DMA1_H

#include "stm32f10x.h"

extern uint8_t isFinished;

// 初始化
void DMA1_Init(void);

// 数据传输
void DMA1_TransmitData(uint32_t srcAddr, uint32_t desAddr, uint8_t dataLen);

#endif
