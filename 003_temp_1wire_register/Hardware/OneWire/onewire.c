/*
 * @Descripttion: 1-wire总线协议软件模拟
 * @Author: JaRyon
 * @version: v1.0
 * @Date: 2025-10-09 11:35:06
 */
#include "onewire.h"

/***************************************************************
  *  @brief     设置单总线输入模式
  *  @param     void
  *	 @return	void
  *  @note      无
  *  @Sample    OneWire_SetInputMode();
 **************************************************************/
void OneWire_SetInputMode(void)
{
    // 接收外来信号 上拉 PA5 mode-00 cnf-10
    GPIOA->CRL &= ~GPIO_CRL_MODE5;
    GPIOA->CRL &= ~GPIO_CRL_CNF5_0;
    GPIOA->CRL |= GPIO_CRL_CNF5_1;
    // 拉高
    GPIOA->BSRR |= GPIO_BSRR_BR5;
}

/***************************************************************
  *  @brief     设置单总线输出模式
  *  @param     void
  *	 @return	void
  *  @note      无
  *  @Sample    OneWire_SetOutputMode();
 **************************************************************/
void OneWire_SetOutputMode(void)
{
    // 输出高低电平 开漏输出 默认拉高 PA5 mode-11 cnf-01
    GPIOA->CRL |= GPIO_CRL_MODE5;
    GPIOA->CRL &= ~GPIO_CRL_CNF5_1;
    GPIOA->CRL |= GPIO_CRL_CNF5_0;

    GPIOA->BSRR = GPIO_BSRR_BS5;
}

/***************************************************************
  *  @brief     单总线初始化配置
  *  @param     void
  *	 @return	void
  *  @note      无
  *  @Sample    OneWire_Init();
 **************************************************************/
void OneWire_Init(void)
{
    // 1. 开启时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    // 2. 默认设置开漏输出
    OneWire_SetOutputMode();
}

/***************************************************************
  *  @brief     发送复位脉冲
  *  @param     void
  *	 @return	int8_t 应答脉冲 0-收到 1-未收到
  *  @note      无
  *  @Sample    int8_t ack = OneWire_ResetPulse();
 **************************************************************/
int8_t OneWire_ResetPulse(void)
{
    int8_t ack = 1;

    // 1. 确保GPIO为开漏输出
    OneWire_SetOutputMode();

    // 2. 拉低总线480µs（复位脉冲）
    GPIOA->BSRR = GPIO_BSRR_BR5; // PA5置低
    Delay_us(500);

    // 3. 释放总线，电平拉高
    OneWire_SetInputMode();
    Delay_us(70); // 等待70µs，检测从设备响应

    // 4. 读取总线状态，检测从设备发出低电平应答脉冲
    ack = OneWire_READ ? NACK : ACK;

    // 5. 采样完毕，等待复位完成
    Delay_us(420);

    // 6. 恢复为输出模式
    OneWire_SetOutputMode();

    return ack;
}

/***************************************************************
  *  @brief     向从设备写入一位数据
  *  @param     uint8_t data 待写入的一位数据
  *	 @return	void
  *  @note      无
  *  @Sample    OneWire_WriteBit(bit);
 **************************************************************/
void OneWire_WriteBit(uint8_t data)
{
    // 1. 输出模式，总线拉低，准备写入数据
    OneWire_SetOutputMode();
    OneWire_LOW();

    // 2. 开始写入数据
    if (data & 0x01) // 写入“1”, 15us内释放总线
    {
        // 2.1 拉低总线,<15us
        OneWire_LOW();
        Delay_us(2);
        // 2.2 写入数据，等待从设备进行数据采样
        OneWire_HIGH();
        Delay_us(65);
    }
    else
    {
        // 2.1 拉低总线，并写入数据0,保持至少60us
        OneWire_LOW();
        Delay_us(65);
        // // 2.2 释放总线
        // OneWire_HIGH();
        // Delay_us(2);
    }

    // 3. 释放总线，电平拉高
    OneWire_SetInputMode();
}


/***************************************************************
  *  @brief     向从设备读取一位数据
  *  @param     void
  *	 @return	uint8_t 读取到的一位数据
  *  @note      无
  *  @Sample    uint8_t bit = OneWire_ReadBit();
 **************************************************************/
uint8_t OneWire_ReadBit(void)
{
    uint8_t bit = 0;

    // 1. 设置为输出模式并拉低总线开始读时隙
    OneWire_SetOutputMode();
    OneWire_LOW();
    Delay_us(2); // 保持低电平1-2μs

    // 2. 释放总线，等待从机发送数据
    OneWire_SetInputMode();
    Delay_us(10);

    // 3. 数据采样，前15us内完成
    bit = OneWire_READ ? 1 : 0;

    // 4. 等待读时隙完成,一共>60us
    Delay_us(50);

    // 5. 回收总线控制权
    OneWire_SetOutputMode();

    return bit;
}


/***************************************************************
  *  @brief     向从设备写入一字节数据
  *  @param     uint8_t data 待写入的一字节数据
  *	 @return	void
  *  @note      无
  *  @Sample    OneWire_WriteByte(byte);
 **************************************************************/
void OneWire_WriteByte(uint8_t data)
{
    // 循环写入
    for (uint8_t i = 0; i < 8; i++)
    {
        OneWire_WriteBit(data & 0x01);
        data >>= 1;
    }
}

/***************************************************************
  *  @brief     向从设备读取一字节数据
  *  @param     void
  *	 @return	uint8_t 读取到的一字节数据
  *  @note      无
  *  @Sample    uint8_t byte = OneWire_ReadByte();
 **************************************************************/
uint8_t OneWire_ReadByte(void)
{
    uint8_t byte = 0x00;
    for (uint8_t i = 0; i < 8; i++)
    {
        uint8_t bit = OneWire_ReadBit();
        byte |= (bit << i);
    }

    return byte;
}
