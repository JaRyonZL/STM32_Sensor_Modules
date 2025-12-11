/*
 * @Descripttion: 
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-05 12:31:07
 */
#ifndef __BUZZER_H
#define __BUZZER_H

#include "stm32f10x.h"
#include "buzzerData.h"

// 初始化
void BUZZER_Init(void);

// 翻转蜂鸣器状态
void BUZZER_Toggle(void);

#endif
