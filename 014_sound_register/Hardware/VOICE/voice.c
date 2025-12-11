/*
 * @Descripttion: 声音传感器驱动文件(.c)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-29 13:05:16
 */
#include "voice.h"

/**
 * @brief      声音传感器初始化
 * @param      void 无
 * @return     void
 * @example    Voice_Init();
 * @attention  
 */
void Voice_Init(void)
{
    // 1. 开启时钟 PA
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    // 2. DO-PA0 浮空输入 mode-00 cnf-01
    GPIOA->CRL &= ~GPIO_CRL_MODE0;
    GPIOA->CRL |= GPIO_CRL_CNF0_0;
    GPIOA->CRL &= ~GPIO_CRL_CNF0_1;
}

/**
 * @brief      检测声音，获取状态 声音足够大-1 正常-0
 * @param      void 无
 * @return     uint8_t
 * @example    uint8_t VibState = Voice_Detect();
 * @attention  
 */
uint8_t Voice_Detect(void)
{
    uint8_t voiceState = 0;

    if ((GPIOA->IDR & GPIO_IDR_IDR0) == 0)
    {
        voiceState = 1;
    }

    return voiceState;
}
