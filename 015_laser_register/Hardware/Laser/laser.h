/*
 * @Descripttion: 激光传感器驱动文件(.h)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-30 21:33:29
 */
#ifndef __LASER_H
#define __LASER_H

/**
 * 引脚连接
 * 
 * -/GND  --->  GND
 * VCC    --->  3.3V
 *  S     --->  PA0
 * 
 */


#include "stm32f10x.h"

void Laser_Init(void);
void Laser_On(void);
void Laser_Off(void);

#endif // !__LASER_H
