/*
 * @Descripttion: 气体检测传感器驱动文件(.c)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-02 10:19:57
 */
#include "mq2.h"

/**
 * @brief      气体检测传感器初始化
 * @param      void 无
 * @return     void
 * @example    MQ2_Init();
 * @attention  
 */
void MQ2_Init(void)
{
    // 1. 开启时钟 PA
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    // 2. DO-PA0 浮空输入 mode-00 cnf-01
    GPIOA->CRL &= ~GPIO_CRL_MODE0;
    GPIOA->CRL |= GPIO_CRL_CNF0_0;
    GPIOA->CRL &= ~GPIO_CRL_CNF0_1;
}

/**
 * @brief      检测气体浓度，获取状态
 * @param      void 无
 * @return     uint8_t
 * @example    uint8_t gasState = MQ2_Detect();
 * @attention  
 */
uint8_t MQ2_Detect(void)
{
    uint8_t gasState = 0;

    if (GPIOA->IDR & GPIO_IDR_IDR0)
    {
        gasState = 1;
    }

    return gasState;
}
