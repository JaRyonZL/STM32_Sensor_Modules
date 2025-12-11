/*
 * @Descripttion: DHT11驱动程序（寄存器方式）
 * @Author: JaRyon
 * @version: v1.0
 * @Date: 2025-10-10 21:56:32
 */
#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f10x.h"
#include "usart.h"
#include "Delay.h"

// 数据线状态
#define DHT11_SDA_HIGH()    {GPIOA->BSRR |= GPIO_BSRR_BR5;} // 拉高
#define DHT11_SDA_LOW()     {GPIOA->BRR |= GPIO_BRR_BR5;}   // 拉低
// 读数据
#define DHT11_READ          (GPIOA->IDR & GPIO_IDR_IDR5)    // 读电平
// 应答与非应答
#define ACK 0
#define NACK 1

// 输入输出模式
typedef enum
{
    INPUT_MODE = 1,
    OUTPUT_MODE
}IOMode;

// 函数声明
// 配置初始化
void DHT11_Init(void);
// IO模式设置
void DHT11_SetIOMode(IOMode mode);
// 发送起始信号
void DHT11_Start(void);
// 等待DHT11响应
int8_t DHT11_Wait4Ack(void);
// 接收DHT11的一位数据
int8_t DHT11_ReadBit(void);
// 接收DHT11的一字节数据
int8_t DHT11_ReadByte(void);
// 读取DHT11发送的数据
// int8_t DHT11_GetHumTemp(int16_t *hunitidy, int16_t *temperature);

uint8_t DHT11_GetHumTemp(uint8_t *buffer);

#endif

