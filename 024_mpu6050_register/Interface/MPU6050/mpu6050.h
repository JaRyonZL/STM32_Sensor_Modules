/*
 * @Descripttion: MPU6050驱动文件(.h)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-11 19:05:01
 */
#ifndef __MPU6050_H
#define __MPU6050_H

#include "stm32f10x.h"
#include "Delay.h"
#include "tim2.h"

/**
 * mpu6050使用引脚
 * 
 * VCC  -->  3.3V
 * GND  -->  GND
 * SCL  -->  PA2
 * SDA  -->  PA3
 * 
 */

// 互补滤波参数
#define FC  10.0f  // 高低频转折频率, 单位hz
#define FS  200.0f // 采样频率, 单位hz
#define COMPL_FILI_PARAM    (1.0f / (1.0f + (FC / FS)))  // 互补滤波参数

 
// 应答与非应答
#define MPU6050_I2C_ACK     0
#define MPU6050_I2C_NACK    1

// MPU6050读写从机地址（默认AD0接地）
#define MPU6050_W_ADD   (0xD0) 
#define MPU6050_R_ADD   (0xD1)

/* 芯片ID寄存器地址 */
#define MPU6050_WHO_AM_I            (0x75)
/* 电源管理寄存器地址 */
#define MPU6050_PWR_MGMT_1          (0x6B)
#define MPU6050_PWR_MGMT_2          (0x6C)
/* 配置寄存器地址 */
#define MPU6050_SMPLRT_DIV          (0x19)
#define MPU6050_CONFIG              (0x1A)
#define MPU6050_GYRO_CONFIG         (0x1B)
#define MPU6050_ACCEL_CONFIG        (0x1C)
/* 3轴加速度计数据寄存器地址 */
#define MPU6050_ACCEL_XOUT_H        (0X3B)
#define MPU6050_ACCEL_XOUT_L        (0X3C)
#define MPU6050_ACCEL_YOUT_H        (0X3D)
#define MPU6050_ACCEL_YOUT_L        (0X3E)
#define MPU6050_ACCEL_ZOUT_H        (0X3F)
#define MPU6050_ACCEL_ZOUT_L        (0X40)
/* 3轴陀螺仪数据寄存器地址 */
#define MPU6050_GYRO_XOUT_H         (0X43)
#define MPU6050_GYRO_XOUT_L         (0X44)
#define MPU6050_GYRO_YOUT_H         (0X45)
#define MPU6050_GYRO_YOUT_L         (0X46)
#define MPU6050_GYRO_ZOUT_H         (0X47)
#define MPU6050_GYRO_ZOUT_L         (0X48)

// ---- MPU6050 I2C软件模拟驱动函数接口声明 ----
void MPU6050_I2C_Init(void);
void MPU6050_I2C_Start(void);
void MPU6050_I2C_Stop(void);
void MPU6050_I2C_SendByte(uint8_t byte);
uint8_t MPU6050_I2C_ReceiveByte(void);
void MPU6050_I2C_Ack(void);
void MPU6050_I2C_Nack(void);
uint8_t MPU6050_I2C_Wait4Ack(void);

// ---- MPU6050上层驱动 ----
void MPU6050_Init(void);
void MPU6050_WriteByte(uint8_t regAdd, uint8_t data);
uint8_t MPU6050_ReadByte(uint8_t regAdd);
void MPU6050_ReadBytes(uint8_t regAdd, uint8_t *buffer, uint8_t size);
uint8_t MPU6050_GetID(void);
// void MPU6050_GetData(int16_t *accX, int16_t *accY, int16_t *accZ, 
//                     int16_t *gyroX, int16_t *gyroY, int16_t *gyroZ);

void MPU6050_Update(void);
double MPU6050_GetAx(void);
double MPU6050_GetAy(void);
double MPU6050_GetAz(void);
double MPU6050_GetGx(void);
double MPU6050_GetGy(void);
double MPU6050_GetGz(void);

void MPU6050_GyroCalc(void);
double MPU6050_GetGyroYaw(void);
double MPU6050_GetGyroPitch(void);
double MPU6050_GetGyroRoll(void);

void MPU6050_AccelCalc(void);
double MPU6050_GetAccYaw(void);
double MPU6050_GetAccPitch(void);
double MPU6050_GetAccRoll(void);

void MPU6050_CompFiliter(void);
double MPU6050_GetYaw(void);
double MPU6050_GetPitch(void);
double MPU6050_GetRoll(void);


#endif
