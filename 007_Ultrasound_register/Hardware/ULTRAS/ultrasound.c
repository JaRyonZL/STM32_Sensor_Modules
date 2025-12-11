/*
 * @Descripttion: HC-SR04超声波模块驱动文件(.c)
 * @Author: JaRyon
 * @version:
 * @Date: 2025-10-27 19:47:38
 */
#include "ultrasound.h"

/**
 * @brief      超声波模块初始化
 * @param      void 无
 * @return     void
 * @example    Ultrasound_Init();
 * @attention  Echo引脚由模块产生信号，MCU接收；Trig引脚由MCU发出信号，模块接收
 */
void Ultrasound_Init(void)
{
    // 开启时钟 PA
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    // trig-PA0 推挽输出 echo-PA1 浮空输入
    GPIOA->CRL |= GPIO_CRL_MODE0;
    GPIOA->CRL &= ~GPIO_CRL_CNF0;

    GPIOA->CRL &= ~GPIO_CRL_MODE1;
    GPIOA->CRL |= GPIO_CRL_CNF1_0;
    GPIOA->CRL &= ~GPIO_CRL_CNF1_1;

    // 初始触发信号置低
    TRIG_LOW;
}

/**
 * @brief      超声波模块收发处理
 * @param      void 无
 * @return     uint16_t
 * @example    uint16_t distance = Ultrasound_Process();
 * @attention  内部调用，不向外展示
 */
static uint32_t Ultrasound_Process(void)
{
    uint32_t count = 0, startTime = 0;

    // ----- GPIO模式下 ------

    // 1. Trig拉高10us，触发模块
    TRIG_HIGH;
    Delay_us(10);
    TRIG_LOW;

    // 2. 等待ehco拉高
    startTime = Systick_GetTick();

    while (ECHO_READ == 0)
    {
        if (Systick_GetTick() - startTime >= 50000)
        {
            return 0;
        }
    }

    // 3. 计时
    count = Systick_GetTick();
    while (ECHO_READ != 0)
    {
        if (Systick_GetTick() - count >= 50000)
        {
            return 0;
        }
    }
    count = Systick_GetTick() - count;

    // 4. 延时维持足够触发间隔
    Delay_ms(200);

    return count;
}

/**
 * @brief      获取超声波测得距离换算
 * @param      void 无
 * @return     uint16_t
 * @example    Distance = Ultrasound_GetDist();
 * @attention  距离单位cm
 */
double Ultrasound_GetDist(void)
{
    uint32_t count = Ultrasound_Process();

    double distance = (count * 0.034) / 2;

    return distance;
}
