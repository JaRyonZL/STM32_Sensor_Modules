/*
 * @Descripttion: 
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-19 10:38:35
 */
#ifndef __MAX30102_I2C_H
#define __MAX30102_I2C_H

#include "stm32f10x.h"
#include "Delay.h"

/**
 * MAX30102 I2C接口引脚
 * 
 * SDA  ---->  PA2
 * SCL  ---->  PA1
 * 
*/

// 宏定义
#define MAX30102_ACK 0
#define MAX30102_NACK 1

// SCL、SDA线拉低拉高
#define MAX30102_SCL_LOW (GPIOA->ODR &= ~GPIO_ODR_ODR1)
#define MAX30102_SCL_HIGH (GPIOA->ODR |= GPIO_ODR_ODR1)

#define MAX30102_SDA_LOW (GPIOA->ODR &= ~GPIO_ODR_ODR2)
#define MAX30102_SDA_HIGH (GPIOA->ODR |= GPIO_ODR_ODR2)

// 主机读取从机信号
#define MAX30102_READ_SDA (GPIOA->IDR & GPIO_IDR_IDR2)

// I2C通讯基本延时
#define MAX30102_I2C_DELAY (Delay_us(3))

// 初始化
void MAX30102_I2C_Init(void);

// 主设备发出起始信号
void MAX30102_I2C_Start(void);

// 主设备发出停止信号
void MAX30102_I2C_Stop(void);

// 主设备发出应答响应
void MAX30102_I2C_Ack(void);

// 主设备发出非应答响应
void MAX30102_I2C_Nack(void);

// 主机等待从机发出响应
uint8_t MAX30102_I2C_Wait4Ack(void);

// 主机向从机写入一个字节的数据（发送）
void MAX30102_I2C_SendByte(uint8_t byte);

// 主机向从机读取一个字节的数据（接收）
uint8_t MAX30102_I2C_ReadByte(void);

#endif
