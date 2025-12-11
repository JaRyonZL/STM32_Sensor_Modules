/*
 * @Descripttion: 雨水传感器驱动文件(.c)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-02 10:19:57
 */
#include "rain.h"

/**
 * @brief      雨水传感器初始化
 * @param      void 无
 * @return     void
 * @example    Rain_Init();
 * @attention  
 */
void Rain_Init(void)
{
    // 1. 开启时钟 PA
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    // 2. DO-PA0 浮空输入 mode-00 cnf-01
    GPIOA->CRL &= ~GPIO_CRL_MODE0;
    GPIOA->CRL |= GPIO_CRL_CNF0_0;
    GPIOA->CRL &= ~GPIO_CRL_CNF0_1;
}

/**
 * @brief      检测雨水量，获取状态
 * @param      void 无
 * @return     uint8_t
 * @example    uint8_t gasState = Rain_Detect();
 * @attention  
 */
uint8_t Rain_Detect(void)
{
    uint8_t rainState = 0;

    if (GPIOA->IDR & GPIO_IDR_IDR0)
    {
        rainState = 1;
    }

    return rainState;
}
