/*
 * @Descripttion: 震动传感器驱动文件(.c)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-29 13:05:16
 */
#include "vibration.h"

/**
 * @brief      震动传感器初始化
 * @param      void 无
 * @return     void
 * @example    Vibration_Init();
 * @attention  
 */
void Vibration_Init(void)
{
    // 1. 开启时钟 PA
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    // 2. DO-PA0 浮空输入 mode-00 cnf-01
    GPIOA->CRL &= ~GPIO_CRL_MODE0;
    GPIOA->CRL |= GPIO_CRL_CNF0_0;
    GPIOA->CRL &= ~GPIO_CRL_CNF0_1;
}

/**
 * @brief      检测震动，获取状态 震动-0 正常-1
 * @param      void 无
 * @return     uint8_t
 * @example    uint8_t VibState = Vibration_Detect();
 * @attention  
 */
uint8_t Vibration_Detect(void)
{
    uint8_t VibState = 0;

    if (GPIOA->IDR & GPIO_IDR_IDR0)
    {
        VibState = 1;
    }

    return VibState;
}
