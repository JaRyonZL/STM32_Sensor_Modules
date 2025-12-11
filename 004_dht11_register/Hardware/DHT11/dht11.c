/*
 * @Descripttion: DHT11驱动程序（寄存器方式）
 * @Author: JaRyon
 * @version: v1.0
 * @Date: 2025-10-10 21:56:32
 */
#include "dht11.h"

/**
 * @brief  DHT11初始化函数
 * @return None
 */
void DHT11_Init(void)
{
    // 开漏输出  PA5 mode-11 cnf-01
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    GPIOA->CRL |= GPIO_CRL_MODE5;
    GPIOA->CRL &= ~GPIO_CRL_CNF5_1;
    GPIOA->CRL |= GPIO_CRL_CNF5_0;

    DHT11_SDA_HIGH();
}

/**
 * @brief  设置DHT11引脚模式
 * @param  mode: 输入模式或输出模式
 * @return None
 */
void DHT11_SetIOMode(IOMode mode)
{
    switch (mode)
    {
    case INPUT_MODE: // 浮空输入
        GPIOA->CRL &= ~(GPIO_CRL_MODE5 | GPIO_CRL_CNF5_1);
        GPIOA->CRL |= GPIO_CRL_CNF5_0;
        break;
    case OUTPUT_MODE:   // 开漏输出
        GPIOA->CRL |= GPIO_CRL_MODE5;
        GPIOA->CRL &= ~GPIO_CRL_CNF5_1;
        GPIOA->CRL |= GPIO_CRL_CNF5_0;
        break;
    default:
        break;
    }
}

/**
 * @brief  发送起始信号
 * @return None
 */
void DHT11_Start(void)
{
    // 1. 主机占用总线
    DHT11_SetIOMode(OUTPUT_MODE);

    // 2. SDA拉低, 发出起始信号
    DHT11_SDA_LOW();
    Delay_ms(20);

    // 3. 主机释放总线
    DHT11_SDA_HIGH();
    DHT11_SetIOMode(INPUT_MODE);
    Delay_us(20);
}

/**
 * @brief  等待DHT11响应
 * @return ACK表示成功，NACK表示失败
 * @attention 利用循环等待结束，避免延时超过或提前造成时序差错
 */
int8_t DHT11_Wait4Ack(void)
{
    // 1. 出现应答信号
    if (!DHT11_READ)
    {
        // 2. 等待DHT11拉低应答完成
        while (!DHT11_READ);

        // 3. 等待DHT11拉高完成，准备接收数据
        while (DHT11_READ);

        return ACK;
    }

    return NACK;
}

/**
 * @brief  读取一个位的数据
 * @return 读取到的位值(0或1)
 * @attention 利用循环等待结束，避免延时超过或提前造成时序差错
 */
// 接收DHT11的一位数据
int8_t DHT11_ReadBit(void)
{
    int8_t bit = 0x00;

    // 1. 等待总线低电平结束
    while (!DHT11_READ);

    // 2. 延时后接收数据
    Delay_us(28);
    if (DHT11_READ)
    {
        bit = 1;
        // 3. 等待总线高电平结束
        while (DHT11_READ);
    }
    else
    {
        bit = 0;
    }

    return bit;
}

/**
 * @brief  读取一个字节的数据
 * @return 读取到的字节值
 */
int8_t DHT11_ReadByte(void)
{
    int8_t byte = 0x00;

    for (uint8_t i = 0; i < 8; i++)
    {
        byte <<= 1;
        byte |= (DHT11_ReadBit() & 0x01);
    }
    return byte;
}

/**
 * @brief  获取温湿度数据
 * @param  buffer: 存储数据的缓冲区
 * @return 1表示成功，0表示失败
 * @attention DHT11自动释放总线，不用手动干预，且逻辑非的判断可能影响时序
 */
uint8_t DHT11_GetHumTemp(uint8_t *buffer)
{
    // 发送起始信号并等待响应
    DHT11_Start();
    if (DHT11_Wait4Ack() == NACK)
    {
        return NACK; // 响应失败
    }

    // 读取5个字节的数据
    for (uint8_t i = 0; i < 5; i++)
    {
        buffer[i] = DHT11_ReadByte();
    }

    // 校验数据
    return (buffer[0] + buffer[1] + buffer[2] + buffer[3] == buffer[4]) ? 1 : 0;
}
