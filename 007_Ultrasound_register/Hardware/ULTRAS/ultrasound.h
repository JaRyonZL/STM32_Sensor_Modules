/*
 * @Descripttion: HC-SR04超声波模块驱动文件(.h)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-27 19:48:01
 */
#ifndef __ULTRASOUND_H
#define __ULTRASOUND_H

#include "stm32f10x.h"
#include "Delay.h"

/**
 * 超声波模块引脚连接
 * 
 * VCC   --->  3.3/5V
 * Trig  --->  PA0 --- 产生触发信号
 * Echo  --->  PA1 --- 接收反馈信号
 * GND   --->  GND
 * 
*/

// Trig拉高拉低
#define TRIG_HIGH   (GPIOA->ODR |= GPIO_ODR_ODR0)
#define TRIG_LOW   (GPIOA->ODR &= ~GPIO_ODR_ODR0)
// 反馈信号读取
#define ECHO_READ   (GPIOA->IDR & GPIO_IDR_IDR1)

void Ultrasound_Init(void);
double Ultrasound_GetDist(void);

#endif
