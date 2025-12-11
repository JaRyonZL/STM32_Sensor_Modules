/*
 * @Descripttion: LED驱动文件(.h)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-25 23:10:52
 */
#ifndef __LED_H
#define __LED_H

#include "stm32f10x.h"

// 宏定义
#define LED1 GPIO_ODR_ODR13

// LED初始化
void LED_Init(void);

// 点亮指定LED灯
void LED_On(uint16_t led);

// 关闭指定LED灯
void LED_Off(uint16_t led);

// 打开一组LED灯
void LED_OnAll(uint16_t leds[], uint8_t size);

// 关闭一组LED灯
void LED_OffAll(uint16_t leds[], uint8_t size);

// 翻转指定LED状态
void LED_Toggle(uint16_t led);

#endif
