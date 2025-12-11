/*
 * @Descripttion:
 * @Author: JaRyon
 * @version:
 * @Date: 2025-10-13 19:05:29
 */
#include "max30102.h"
#include "Delay.h"
#include "oled.h"
#include <stdio.h>

// 全局变量：存储原始数据和处理结果
uint32_t red_data[32], ir_data[32]; // FIFO最大32个样本
uint8_t data_count = 0;             // 实际读取的样本数
uint8_t hr = 0;                     // 心率结果
uint8_t spo2 = 0;                   // 血氧结果

int main(void)
{
    // 1. 初始化外设
    Systick_Init();
    MAX30102_Init();
    OLED_Init();
    OLED_ClearAll();
    // 初始化显示占位符
    OLED_ShowString(2, 25, "HR: ", 6);
    OLED_ShowString(2, 35, "SpO2: ", 6);
    OLED_ShowString(2, 45, "Temp: ", 6);

    // 2. MAX30102启动初始化
    // 2.1 复位
    MAX30102_WriteByte(0x40, 0x09);
    Delay_ms(10);
    // 2.2 配置FIFO 数据采样两次 开启满滚 剩余3触发近空中断
    MAX30102_WriteByte(0x33, 0x08);
    // 2.3 SPO2 寄存器配置
    MAX30102_WriteByte(0x37, 0x0A);
    // 2.4 配置LED电流（光强度控制） 3.0mA
    MAX30102_WriteByte(0x0F, 0x0C); // 红光LED
    MAX30102_WriteByte(0x0F, 0x0D); // 红外光LED
    // 2.5 使能中断（数据就绪提醒）
    MAX30102_WriteByte(0xE0, 0x02); // 开启近满中断
    MAX30102_WriteByte(0x02, 0x03); // 开启温度就绪中断
    // 2.6 设置SPO2模式，启动LED 以及 IR LED
    MAX30102_WriteByte(0x03, 0x09);

    while (1)
    {
        // 中断触发
        if (isTriINT == 1)
        {
            // 清除标志位
            isTriINT = 0;

            uint8_t intState1 = MAX30102_GetINTRegVal(0x00);
            uint8_t intState2 = MAX30102_GetINTRegVal(0x01);

            // 四种触发中断的情况
            // 1. 处理FIFO近满（A_FULL）
            if (intState1 & (1 << 7)) // A_FULL位（B7）为1
            {
                OLED_ShowString(2, 5, "FIFO Almost Full!", 6);
                // 可选操作：立即强制读取FIFO数据，避免溢出
                MAX30102_ReadFIFO(ir_data, red_data, &data_count);
                Delay_ms(300);
            }

            // 2. 处理环境光溢出（ALC_OVF）
            if (intState1 & (1 << 5)) // ALC_OVF位（B5）为1
            {
                OLED_ShowString(2, 15, "ALC Overflow!", 6);
                Delay_ms(500);
            }

            // 3. 处理FIFO数据就绪（PPG_RDY）
            if (intState1 & (1 << 6)) // PPG_RDY位（B6）为1
            {
                MAX30102_ReadFIFO(ir_data, red_data, &data_count);
                if (data_count > 0)
                {
                    SimpleAlgorithm(ir_data, red_data, &data_count);
                    OLED_ShowDecNum(35, 25, hr, 3, 6);
                    OLED_ShowDecNum(55, 35, spo2, 2, 6);
                }
            }

            // 4. 处理温度数据就绪（DIE_TEMP_RDY）
            if (intState2 & (1 << 1)) // DIE_TEMP_RDY位（B1）为1
            {
                uint8_t temp_int = MAX30102_ReadByte(0x1F);
                uint8_t temp_frac = MAX30102_ReadByte(0x20);
                float temperature = temp_int + (temp_frac >> 4) * 0.0625f;
                OLED_ShowFloat(55, 45, temperature, 2, 2, 6); // 显示温度（需实现浮点数显示函数）
            }
        }

        OLED_Update();
    }
}
