/*
 * @Descripttion: 人体红外感应传感器可重复模式驱动文件(.c)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-03 13:39:44
 */
#include "body_hw.h"

/**
 * @brief      人体红外感应传感器初始化
 * @param      void 无
 * @return     void
 * @example    BodyHW_Init();
 * @attention  
 */
void BodyHW_Init(void)
{
    // 1. 开启时钟 PA
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    // 2. PA0 浮空输入 mode-00 cnf-01
    GPIOA->CRL &= ~GPIO_CRL_MODE0;
    GPIOA->CRL |= GPIO_CRL_CNF0_0;
    GPIOA->CRL &= ~GPIO_CRL_CNF0_1;
}

/**
 * @brief      人体经过检测，获取状态 有人经过-1 无人-0
 * @param      void 无
 * @return     uint8_t
 * @example    uint8_t bodyCheck = BodyHW_Detect();
 * @attention  有人经过时端口输出高电平
 */
uint8_t BodyHW_Detect(void)
{
    uint8_t bodyCheck = 0;

    if (GPIOA->IDR & GPIO_IDR_IDR0)
    {
        bodyCheck = 1;
    }

    return bodyCheck;
}
