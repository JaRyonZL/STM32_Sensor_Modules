/*
 * @Descripttion: MPU6050驱动文件(.c)
 * @Author: JaRyon
 * @version:
 * @Date: 2025-11-11 19:04:52
 */
#include "mpu6050.h"
#include "math.h"

// 三轴加速度
static double Ax, Ay, Az;
// 三轴角速度
static double Gx, Gy, Gz;
// 陀螺仪解算欧拉角
static double Gyro_Yaw, Gyro_Pitch, Gyro_Roll;
// 加速度计解算欧拉角
static double Acc_Yaw, Acc_Pitch, Acc_Roll;
// 互补滤波后的欧拉角
static double Yaw, Pitch, Roll;

/**
 * @brief      mpu6050的I2C总线时钟线电平输出
 * @param      uint8_t bit 发送的高低电平表示
 * @return     void 无
 * @example    MPU6050_I2C_WriteSCL(1);
 * @attention  内部调用
 * @attention  端口变化时修改端口序号即可，且电平错误默认拉高
 */
static void MPU6050_I2C_WriteSCL(uint8_t bit)
{
    switch (bit)
    {
    case 1:
        GPIOA->BSRR |= GPIO_BSRR_BS2;
        break;
    case 0:
        GPIOA->BRR |= GPIO_BRR_BR2;
        break;
    default:
        GPIOA->BSRR |= GPIO_BSRR_BS2;
        break;
    }

    // Delay_us(10); // 延时10us (避免高频时MPU6050跟不上)
}

/**
 * @brief      mpu6050的I2C总线数据线电平输出
 * @param      uint8_t bit 发送的高低电平表示
 * @return     void 无
 * @example    MPU6050_I2C_WriteSDA(1);
 * @attention  内部调用
 * @attention  端口变化时修改端口序号即可，且电平错误默认拉高
 */
static void MPU6050_I2C_WriteSDA(uint8_t bit)
{
    switch (bit)
    {
    case 1:
        GPIOA->BSRR |= GPIO_BSRR_BS3;
        break;
    case 0:
        GPIOA->BRR |= GPIO_BRR_BR3;
        break;
    default:
        GPIOA->BSRR |= GPIO_BSRR_BS3;
        break;
    }

    // Delay_us(10); // 延时10us (避免高频时MPU6050跟不上)
}

/**
 * @brief      mpu6050的I2C总线数据线电平输出
 * @param      void 无
 * @return     uint8_t 返回读取的数值
 * @example    uint8_t ack = MPU6050_I2C_ReadSDA();
 * @attention  内部调用
 * @attention  端口变化时修改端口序号即可，且电平错误默认拉高
 */
static uint8_t MPU6050_I2C_ReadSDA(void)
{
    return (GPIOA->IDR & GPIO_IDR_IDR3) ? 1 : 0;
}

/**
 * @brief      MPU6050的I2C初始化
 * @param      void 无
 * @return     void
 * @example    MPU6050_I2C_Init();
 * @attention  配置相应时钟以及端口
 */
void MPU6050_I2C_Init(void)
{
    // 1. 时钟：GPIOA
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    // 2. 端口：SCL-PA2 SDA-PA3 开漏
    GPIOA->CRL |= (GPIO_CRL_MODE2 | GPIO_CRL_MODE3);
    GPIOA->CRL |= (GPIO_CRL_CNF2_0 | GPIO_CRL_CNF3_0);
    GPIOA->CRL &= ~(GPIO_CRL_CNF2_1 | GPIO_CRL_CNF3_1);
    // 3. SCL SDA默认拉高，释放总线控制
    GPIOA->BSRR |= GPIO_BSRR_BS2;
    GPIOA->BSRR |= GPIO_BSRR_BS3;
}

/**
 * @brief      I2C发送起始信号
 * @param      void 无
 * @return     void
 * @example    MPU6050_I2C_Start();
 * @attention
 */
void MPU6050_I2C_Start(void)
{
    // 1. 拉高SDA SCL总线，保证起始均为高
    MPU6050_I2C_WriteSDA(1);
    MPU6050_I2C_WriteSCL(1);
    // 2. SDA拉低，发出起始信号
    MPU6050_I2C_WriteSDA(0);
    // 3. SCL拉低，起始信号结束
    MPU6050_I2C_WriteSCL(0);
}

/**
 * @brief      I2C发送停止信号
 * @param      void 无
 * @return     void
 * @example    MPU6050_I2C_Stop();
 * @attention
 */
void MPU6050_I2C_Stop(void)
{
    // 1. SDA拉低 SCL拉高
    MPU6050_I2C_WriteSDA(0);
    MPU6050_I2C_WriteSCL(1);
    // 2. SDA拉高，发出停止信号
    MPU6050_I2C_WriteSDA(1);
}

/**
 * @brief      I2C发送单字节数据
 * @param      uint8_t byte 待发送单字节数据
 * @return     void
 * @example    MPU6050_I2C_SendByte(0xD0);
 * @attention
 */
void MPU6050_I2C_SendByte(uint8_t byte)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        // 1. 拉低总线，准备数据发送
        MPU6050_I2C_WriteSCL(0);
        MPU6050_I2C_WriteSDA(0);
        // 2. 发送数据 高位先行 取出位为1则拉高SDA，反之拉低
        if (byte & 0x80)
        {
            MPU6050_I2C_WriteSDA(1);
        }
        else
        {
            MPU6050_I2C_WriteSDA(0);
        }
        byte <<= 1;
        
        // 3. 拉高SCL，等待接收数据
        MPU6050_I2C_WriteSCL(1);
        // 4. 拉低SCL，一位数据发送完毕
        MPU6050_I2C_WriteSCL(0);
    }
}

/**
 * @brief      I2C接收单字节数据
 * @param      void
 * @return     uint8_t 接受的数据
 * @example    uint8_t data = MPU6050_I2C_ReceiveByte();
 * @attention
 */
uint8_t MPU6050_I2C_ReceiveByte(void)
{
    uint8_t data = 0x00;

    // 1. 释放SDA，拉低SCL，总线控制权交给从机
    MPU6050_I2C_WriteSDA(1);
    MPU6050_I2C_WriteSCL(0);

    // 2. 数据接收阶段
    for (uint8_t i = 0; i < 8; i++)
    {
        // 2.1 拉高SCL，准备读取数据
        MPU6050_I2C_WriteSCL(1);
        // 2.2 主机进行数据采样
        data <<= 1;
        if (MPU6050_I2C_ReadSDA())
        {
            data |= 0x01;
        }
        // 2.3 拉低SCL，主机结束数据采样
        MPU6050_I2C_WriteSCL(0);
    }

    return data;
}

/**
 * @brief      主机发送应答响应 0
 * @param      void
 * @return     uint8_t 接受的数据
 * @example    MPU6050_I2C_Ack();
 * @attention  主机应答后一般从机会继续控制数据总线，因此发完后直接释放数据总线
 */
void MPU6050_I2C_Ack(void)
{
    // 1. SDA拉高，释放总线，SCL拉低
    MPU6050_I2C_WriteSDA(1);
    MPU6050_I2C_WriteSCL(0);
    // 2. SDA拉低，发送应答
    MPU6050_I2C_WriteSDA(0);
    // 3. SCL拉高，等待从机接收应答
    MPU6050_I2C_WriteSCL(1);
    // 4. SCL拉低，结束从机的数据采样
    MPU6050_I2C_WriteSCL(0);
    // 5. SDA拉高，释放总线控制权
    MPU6050_I2C_WriteSDA(1);
}

/**
 * @brief      主机发送非应答响应 1
 * @param      void
 * @return     uint8_t 接受的数据
 * @example    MPU6050_I2C_Nack();
 * @attention  由于SDA已经拉高，因此非应答时无需重复拉高
 */
void MPU6050_I2C_Nack(void)
{
    // 1. SDA拉高，释放总线，SCL拉低
    MPU6050_I2C_WriteSDA(1);
    MPU6050_I2C_WriteSCL(0);
    // 2. SCL拉高，等待从机接收应答
    MPU6050_I2C_WriteSCL(1);
    // 3. SCL拉低，结束从机的数据采样
    MPU6050_I2C_WriteSCL(0);
}

/**
 * @brief      主机等待从机应答（主机接收应答响应）
 * @param      void 无
 * @return     uint8_t 主机收到的应答响应 0-应答 1-非应答
 * @example    uint8_t ack = MPU6050_I2C_Wait4Ack();
 * @attention
 */
uint8_t MPU6050_I2C_Wait4Ack(void)
{
    uint8_t ack;

    // 1. SCL拉低，准备接收从机应答
    MPU6050_I2C_WriteSCL(0);
    // 2. SDA拉高，释放总线控制权
    MPU6050_I2C_WriteSDA(1);
    // 3. SCL拉高，开始数据采样
    MPU6050_I2C_WriteSCL(1);
    ack = MPU6050_I2C_ReadSDA();
    // 4. SCL拉低，结束采样
    MPU6050_I2C_WriteSCL(0);

    return (ack ? MPU6050_I2C_NACK : MPU6050_I2C_ACK);
}

/**
 * @brief      主机向MPU6050写入数据
 * @param      uint8_t regAdd 写入的对应寄存器地址
 * @param      uint8_t data 待写入的数据
 * @return     void
 * @example    MPU6050_WriteByte(regAdd, data);
 * @attention
 */
void MPU6050_WriteByte(uint8_t regAdd, uint8_t data)
{
    // 1. 起始信号
    MPU6050_I2C_Start();
    // 2. 写从机地址
    MPU6050_I2C_SendByte(MPU6050_W_ADD);
    MPU6050_I2C_Wait4Ack();
    // 3. 写寄存器地址
    MPU6050_I2C_SendByte(regAdd);
    MPU6050_I2C_Wait4Ack();
    // 4. 写数据
    MPU6050_I2C_SendByte(data);
    MPU6050_I2C_Wait4Ack();
    // 5. 发送停止信号
    MPU6050_I2C_Stop();
}

/**
 * @brief      主机读取MPU6050寄存器数据
 * @param      uint8_t regAdd 待读取的寄存器地址
 * @return     uint8_t 接收到的数据
 * @example    MPU6050_ReadByte(regAdd);
 * @attention
 */
uint8_t MPU6050_ReadByte(uint8_t regAdd)
{
    uint8_t data = 0x00;

    // 1. 起始信号
    MPU6050_I2C_Start();
    // 2. 写从机地址
    MPU6050_I2C_SendByte(MPU6050_W_ADD);
    MPU6050_I2C_Wait4Ack();
    // 3. 写寄存器地址
    MPU6050_I2C_SendByte(regAdd);
    MPU6050_I2C_Wait4Ack();
    // 4. 再次发出起始信号
    MPU6050_I2C_Start();
    // 5. 发送读从机地址
    MPU6050_I2C_SendByte(MPU6050_R_ADD);
    MPU6050_I2C_Wait4Ack(); // 主机释放总线，从机拿到数据总线控制权
    // 6. 读取从机发送数据
    data = MPU6050_I2C_ReceiveByte();
    // 7. 主机发送非应答，接收单字节数据完成
    MPU6050_I2C_Nack();
    // 8. 停止信号
    MPU6050_I2C_Stop();

    return data;
}

/**
 * @brief      主机读取MPU6050连续多个寄存器数据
 * @param      uint8_t regAdd 待读取的首寄存器地址
 * @param      uint8_t *buffer 存放读取的数据的数组
 * @param      uint8_t size 读取的数据数量
 * @return     void
 * @example    MPU6050_ReadBytes(regAdd, buffer, size);
 * @attention
 */
void MPU6050_ReadBytes(uint8_t regAdd, uint8_t *buffer, uint8_t size)
{
    // 1. 起始信号
    MPU6050_I2C_Start();
    // 2. 写从机地址
    MPU6050_I2C_SendByte(MPU6050_W_ADD);
    MPU6050_I2C_Wait4Ack();
    // 3. 写寄存器地址
    MPU6050_I2C_SendByte(regAdd);
    MPU6050_I2C_Wait4Ack();
    // 4. 再次发出起始信号
    MPU6050_I2C_Start();
    // 5. 发送读从机地址
    MPU6050_I2C_SendByte(MPU6050_R_ADD);
    MPU6050_I2C_Wait4Ack(); // 主机释放总线，从机拿到数据总线控制权
    // 6. 读取从机发送数据
    for (uint8_t i = 0; i < size; i++)
    {
        buffer[i] = MPU6050_I2C_ReceiveByte();
        if (i < size - 1)
        {
            MPU6050_I2C_Ack();
        }
        else
        {
            // 7. 主机发送非应答，接收多字节数据完成
            MPU6050_I2C_Nack();
        }
    }
    
    // 8. 停止信号
    MPU6050_I2C_Stop();
}

/**
 * @brief      MPU6050启动配置初始化
 * @param      void 无
 * @return     void
 * @example    MPU6050_Init();
 * @attention
 */
void MPU6050_Init(void)
{
    // 1. I2C配置初始化
    MPU6050_I2C_Init();
    // 2. 电源管理初始化配置 使用陀螺仪X时钟
    MPU6050_WriteByte(MPU6050_PWR_MGMT_1, 0x01);
    MPU6050_WriteByte(MPU6050_PWR_MGMT_2, 0x00);
    // 3. 采样频率配置 5分频
    MPU6050_WriteByte(MPU6050_SMPLRT_DIV, 0x04);
    // 4. 配置寄存器初始化 低通滤波-110-最平滑
    MPU6050_WriteByte(MPU6050_CONFIG, 0x06);
    // 5. GYRO配置寄存器初始化 满量程最大-11 +-2000
    MPU6050_WriteByte(MPU6050_GYRO_CONFIG, 0x18);
    // 6. ACCEL配置寄存器初始化 满量程最大-11 +-16g
    MPU6050_WriteByte(MPU6050_ACCEL_CONFIG, 0x18);
}

/**
 * @brief      获取MPU6050设备ID号
 * @param      void 无
 * @return     void
 * @example    MPU6050_GetID();
 * @attention
 */
uint8_t MPU6050_GetID(void)
{
    return MPU6050_ReadByte(MPU6050_WHO_AM_I);
}



/**
 * @brief      更新MPU6050获取的六轴数据
 * @param      void 无
 * @return     void
 * @example    MPU6050_Update();
 * @attention  * 4.8828e-4f   * 6.1035e-2f 注意该函数执行时间不可太慢
 */
void MPU6050_Update(void)
{
    uint8_t buffer[14];
    int16_t ax, ay, az, gx, gy, gz;

    MPU6050_ReadBytes(MPU6050_ACCEL_XOUT_H, buffer, 14);

    ax = (buffer[0] << 8) | buffer[1];
    ay = (buffer[2] << 8) | buffer[3];
    az = (buffer[4] << 8) | buffer[5];
    gx = (buffer[8] << 8) | buffer[9];
    gy = (buffer[10] << 8) | buffer[11];
    gz = (buffer[12] << 8) | buffer[13];

    // 零漂去除
    gx += 29;
    gy += 35;
    gz -= 8;
    ax -= 325;
    ay -= 10;
    az -= 0;

    // 转换(似乎不能 移位int16 -> double 进行隐式转换)
    Ax = ax * 4.8828e-4f;
    Ay = ay * 4.8828e-4f;
    Az = az * 4.8828e-4f;
    Gx = gx * 6.1035e-2f;
    Gy = gy * 6.1035e-2f;
    Gz = gz * 6.1035e-2f;
}

/**
 * @brief      获取MPU6050计算的X轴加速度
 * @param      void 无
 * @return     void
 * @example    double ax = MPU6050_GetAx();
 * @attention
 */
double MPU6050_GetAx(void)
{
    return Ax;
}

/**
 * @brief      获取MPU6050计算的y轴加速度
 * @param      void 无
 * @return     void
 * @example    double ay = MPU6050_GetAy();
 * @attention
 */
double MPU6050_GetAy(void)
{
    return Ay;
}

/**
 * @brief      获取MPU6050计算的z轴加速度
 * @param      void 无
 * @return     void
 * @example    double az = MPU6050_GetAz();
 * @attention
 */
double MPU6050_GetAz(void)
{
    return Az;
}

/**
 * @brief      获取MPU6050计算的x轴角速度
 * @param      void 无
 * @return     void
 * @example    double gx = MPU6050_GetGx();
 * @attention
 */
double MPU6050_GetGx(void)
{
    return Gx;
}

/**
 * @brief      获取MPU6050计算的y轴角速度
 * @param      void 无
 * @return     void
 * @example    double gy = MPU6050_GetGy();
 * @attention
 */
double MPU6050_GetGy(void)
{
    return Gy;
}

/**
 * @brief      获取MPU6050计算的z轴角速度
 * @param      void 无
 * @return     void
 * @example    double gz = MPU6050_GetGz();
 * @attention
 */
double MPU6050_GetGz(void)
{
    return Gz;
}

/**
 * @brief      对MPU6050的陀螺仪数据解算欧拉角
 * @param      void 无
 * @return     void
 * @example    MPU6050_GyroCalc();
 * @attention  注意频率，每5ms进行一次解算即可
 * @attention  注意使用上一次融合的数据作初值进行解算，这样才能有效减少漂移
 */
void MPU6050_GyroCalc(void)
{
    // 陀螺仪三轴角速度结算欧拉角
    Gyro_Pitch = Pitch + Gy * 0.005;
    Gyro_Roll = Roll + Gx * 0.005;
    Gyro_Yaw = Yaw + Gz * 0.005;
}

/**
 * @brief      对MPU6050的加速度计数据解算欧拉角
 * @param      void 无
 * @return     void
 * @example    MPU6050_AccelCalc();
 * @attention  偏航角无法通过加速度计获得
 */
void MPU6050_AccelCalc(void)
{
    // 陀螺仪三轴角速度结算欧拉角
    Acc_Pitch = (-1) * atan2(Ax, Az) / 3.1415927f * 180.0f;
    Acc_Roll = atan2(Ay, Az) / 3.1415927f * 180.0f;
    Acc_Yaw = 0.0f;
}

/**
 * @brief      获取陀螺仪解算的偏航角Yaw
 * @param      void 无
 * @return     void
 * @example    double Gyro_Yaw = MPU6050_GetGyroYaw();
 * @attention
 */
double MPU6050_GetGyroYaw(void)
{
    return Gyro_Yaw;
}

/**
 * @brief      获取陀螺仪解算的俯仰角Pitch
 * @param      void 无
 * @return     void
 * @example    double Gyro_Pitch = MPU6050_GetGyroPitch();
 * @attention
 */
double MPU6050_GetGyroPitch(void)
{
    return Gyro_Pitch;
}

/**
 * @brief      获取陀螺仪解算的滚转角(翻滚角)Roll
 * @param      void 无
 * @return     void
 * @example    double Gyro_Roll = MPU6050_GetGyroRoll();
 * @attention
 */
double MPU6050_GetGyroRoll(void)
{
    return Gyro_Roll;
}

/**
 * @brief      获取加速度计解算的偏航角Yaw
 * @param      void 无
 * @return     void
 * @example    double Acc_Yaw = MPU6050_GetAccYaw();
 * @attention
 */
double MPU6050_GetAccYaw(void)
{
    return Acc_Yaw;
}

/**
 * @brief      获取加速度计解算的俯仰角Pitch
 * @param      void 无
 * @return     void
 * @example    double Acc_Pitch = MPU6050_GetAccPitch();
 * @attention
 */
double MPU6050_GetAccPitch(void)
{
    return Acc_Pitch;
}

/**
 * @brief      获取加速度计解算的滚转角(翻滚角)Roll
 * @param      void 无
 * @return     void
 * @example    double Acc_Roll = MPU6050_GetAccRoll();
 * @attention
 */
double MPU6050_GetAccRoll(void)
{
    return Acc_Roll;
}

/**
 * @brief      互补滤波进行数据融合
 * @param      void 无
 * @return     void
 * @example    MPU6050_CompFiliter();
 * @attention
 */
void MPU6050_CompFiliter(void)
{
    Yaw = Gyro_Yaw;
    Pitch = COMPL_FILI_PARAM * Gyro_Pitch + (1 - COMPL_FILI_PARAM) * Acc_Pitch;
    Roll = COMPL_FILI_PARAM * Gyro_Roll + (1 - COMPL_FILI_PARAM) * Acc_Roll;
}

/**
 * @brief      获取数据融合后的偏航角Yaw
 * @param      void 无
 * @return     void
 * @example    double yaw = MPU6050_GetYaw();
 * @attention
 */
double MPU6050_GetYaw(void)
{
    return Yaw;
}

/**
 * @brief      获取数据融合后的俯仰角Pitch
 * @param      void 无
 * @return     void
 * @example    double pitch = MPU6050_GetPitch();
 * @attention
 */
double MPU6050_GetPitch(void)
{
    return Pitch;
}

/**
 * @brief      获取数据融合后的滚转角(翻滚角)Roll
 * @param      void 无
 * @return     void
 * @example    double Roll = MPU6050_GetRoll();
 * @attention
 */
double MPU6050_GetRoll(void)
{
    return Roll;
}




// /**
//  * @brief      获取MPU6050六轴数据
//  * @param      uint16_t *accX   指针传递 - 加速度计X轴 数据
//  * @param      uint16_t *accY   指针传递 - 加速度计Y轴 数据
//  * @param      uint16_t *accZ   指针传递 - 加速度计Z轴 数据
//  * @param      uint16_t *gyroX  指针传递 - 陀螺仪X轴 数据
//  * @param      uint16_t *gyroY  指针传递 - 陀螺仪Y轴 数据
//  * @param      uint16_t *gyroZ  指针传递 - 陀螺仪Z轴 数据
//  * @return     void
//  * @example    MPU6050_GetData(&AX, &AY, &AZ, &GX, &GY, &GZ);
//  * @attention
//  */
// void MPU6050_GetData(int16_t *accX, int16_t *accY, int16_t *accZ,
//                      int16_t *gyroX, int16_t *gyroY, int16_t *gyroZ)
// {
//     int16_t dataH, dataL;

//     dataH = MPU6050_ReadByte(MPU6050_ACCEL_XOUT_H);
//     dataL = MPU6050_ReadByte(MPU6050_ACCEL_XOUT_L);
//     *accX = (dataH << 8) | dataL;

//     dataH = MPU6050_ReadByte(MPU6050_ACCEL_YOUT_H);
//     dataL = MPU6050_ReadByte(MPU6050_ACCEL_YOUT_L);
//     *accY = (dataH << 8) | dataL;

//     dataH = MPU6050_ReadByte(MPU6050_ACCEL_ZOUT_H);
//     dataL = MPU6050_ReadByte(MPU6050_ACCEL_ZOUT_L);
//     *accZ = (dataH << 8) | dataL;

//     dataH = MPU6050_ReadByte(MPU6050_GYRO_XOUT_H);
//     dataL = MPU6050_ReadByte(MPU6050_GYRO_XOUT_L);
//     *gyroX = (dataH << 8) | dataL;

//     dataH = MPU6050_ReadByte(MPU6050_GYRO_YOUT_H);
//     dataL = MPU6050_ReadByte(MPU6050_GYRO_YOUT_L);
//     *gyroY = (dataH << 8) | dataL;

//     dataH = MPU6050_ReadByte(MPU6050_GYRO_ZOUT_H);
//     dataL = MPU6050_ReadByte(MPU6050_GYRO_ZOUT_L);
//     *gyroZ = (dataH << 8) | dataL;
// }
