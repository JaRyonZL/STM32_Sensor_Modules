/*
 * @Descripttion: 
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-13 19:06:53
 */
#ifndef __MAX30102_H__
#define __MAX30102_H__

#include "stm32f10x.h"
#include "max30102_i2c.h"
#include "Delay.h"

/**
 * MAX30102 引脚
 * 
 * VIN  ---->  VCC
 * GND  ---->  GND
 * INT  ---->  PA0
 * 
*/

// 读写从机设备ID
#define W_ADDR  0xAE
#define R_ADDR  0xAF

// 中断触发标志位
extern uint8_t isTriINT;

void MAX30102_Init(void);
void MAX30102_WriteByte(uint8_t byte, uint8_t regAddr);
uint8_t MAX30102_ReadByte(uint8_t regAddr);
void MAX30102_ReadBytes(uint8_t regAddr, uint8_t *bytes, uint8_t size);

uint8_t MAX30102_GetINTRegVal(uint8_t INTRegAddr);
void MAX30102_ReadFIFO(uint32_t *fifo_IRData, uint32_t *fifoLEDData, uint8_t *sampCount);

void SimpleAlgorithm(uint32_t *fifo_IRData, uint32_t *fifoLEDData, uint8_t *sampCount);

#endif /* __max30102_H__ */
/*** (C) COPYRIGHT 2025 END OF FILE ***/
