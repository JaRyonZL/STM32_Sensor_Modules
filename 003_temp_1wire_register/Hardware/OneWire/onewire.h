/*
 * @Descripttion: 单总线协议
 * @Author: JaRyon
 * @version: v1.0 
 * @Date: 2025-10-09 11:35:15
 */
#ifndef __ONE_WIRE_H
#define __ONE_WIRE_H

#include "stm32f10x.h"
#include "Delay.h"


// 信号线拉高拉低
#define OneWire_HIGH()   {GPIOA->ODR |= GPIO_ODR_ODR5;}
#define OneWire_LOW()   {GPIOA->ODR &= ~GPIO_ODR_ODR5;}
// 读取信号线电平
#define OneWire_READ     (GPIOA->IDR & GPIO_IDR_IDR5)
// 应答与非应答
#define ACK     0
#define NACK    1

void OneWire_SetInputMode(void);
void OneWire_SetOutputMode(void);

void OneWire_Init(void);
int8_t OneWire_ResetPulse(void);
void OneWire_WriteBit(uint8_t data);
uint8_t OneWire_ReadBit(void);
void OneWire_WriteByte(uint8_t data);
uint8_t OneWire_ReadByte(void);

#endif // !__ONE_WIRE_H

