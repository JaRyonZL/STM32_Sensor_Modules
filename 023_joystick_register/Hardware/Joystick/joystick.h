#ifndef __JOYSTICK_H
#define __JOYSTICK_H

#include <stm32f10x.h>
#include "Systick.h"

/**
 * 双轴摇杆PS2引脚连接（未使用按键）
 * 
 * VCC --> 5V
 * GND --> GND
 * VRX --> PA0
 * VRY --> PA1
 * 
 */

void Joystick_Init(void);
void Joystick_ConvXY(void);
uint32_t Joystick_GetX(void);
uint32_t Joystick_GetY(void);
uint8_t Joystick_GetSW(void);

#endif /* __joystick_H__ */
/*** (C) COPYRIGHT 2025 END OF FILE ***/
 
