/*
 * @Descripttion: 外接电源模式下的DS18B20驱动
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-09 11:35:58
 */
#include "ds18b20.h"

/***************************************************************
  *  @brief     读取温度(外接电源模式)
  *  @param     float *T 传址 获取的温度   
  *	 @return	uint8_t DS18B20应答检测状态
  *  @note      无
  *  @Sample    DS18B20_StartConvT(&T);
 **************************************************************/
uint8_t DS18B20_StartConvT(float *T)
{
    uint8_t TL, TH;
    uint16_t raw;

    // 1. DS18B20应答检测
    OneWire_ResetPulse();
    if (OneWire_ResetPulse() == NACK) {   return NO_DETECT;}

    // 2. 发送ROM操作指令
    // 2.1 跳过ROM
    OneWire_WriteByte(SKIP_ROM); 

    // 3. 启动温度转换，等待转换(<750ms)
    OneWire_WriteByte(CONV_T); 
    Delay_ms(650);

    // 4. 再次发生复位脉冲，等待应答
    if (OneWire_ResetPulse() == NACK) {   return NO_DETECT;}

    // 5. 发送ROM操作指令
    // 5.1 跳过ROM
    OneWire_WriteByte(SKIP_ROM);

    // 6. 发送功能指令
    // 6.1 读暂存器
    OneWire_WriteByte(READ_SCRATCHPAD); 

    // 7. 记录读出的两字节温度数据
    TL = OneWire_ReadByte();    // LSB
    TH = OneWire_ReadByte();    // MSB
    // 7.1 合并高低位
    raw = (TH << 8) | TL;
    *T = raw * 0.0625f;  // 转换温度值

    return DETECTED;
}

