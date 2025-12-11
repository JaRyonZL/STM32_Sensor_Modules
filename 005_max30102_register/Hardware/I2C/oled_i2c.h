#ifndef __OLED_I2C_H
#define __OLED_I2C_H

#include "stm32f10x.h"
#include "Delay.h"

/**
 * OLED I2C接口引脚
 * 
 * SDA  ---->  PB13
 * SCL  ---->  PB14
 * 
*/

// 宏定义
#define OLED_ACK 0
#define OLED_NACK 1

// SCL、SDA线拉低拉高
#define OLED_SCL_LOW (GPIOB->ODR &= ~GPIO_ODR_ODR14)
#define OLED_SCL_HIGH (GPIOB->ODR |= GPIO_ODR_ODR14)

#define OLED_SDA_LOW (GPIOB->ODR &= ~GPIO_ODR_ODR13)
#define OLED_SDA_HIGH (GPIOB->ODR |= GPIO_ODR_ODR13)

// 主机读取从机信号
#define OLED_READ_SDA (GPIOB->IDR & GPIO_IDR_IDR13)

// I2C通讯基本延时
#define OLED_I2C_DELAY (Delay_us(10))

// 初始化
void OLED_I2C_Init(void);

// 主设备发出起始信号
void OLED_I2C_Start(void);

// 主设备发出停止信号
void OLED_I2C_Stop(void);

// 主设备发出应答响应
void OLED_I2C_Ack(void);

// 主设备发出非应答响应
void OLED_I2C_Nack(void);

// 主机等待从机发出响应
uint8_t OLED_I2C_Wait4Ack(void);

// 主机向从机写入一个字节的数据（发送）
void OLED_I2C_SendByte(uint8_t byte);

// 主机向从机读取一个字节的数据（接收）
uint8_t OLED_I2C_ReadByte(void);

#endif
