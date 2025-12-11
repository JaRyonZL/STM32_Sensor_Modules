#include "ir_track.h"

/**
 * @brief      红外循迹模块初始化
 * @param      void 无
 * @return     void
 * @example    IR_Track_Init();
 * @attention  
 */
void IR_Track_Init(void)
{
    // 控制端口的初始化 PA0
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    // 浮空输入 mode-00 cnf-01
    GPIOA->CRL &= ~GPIO_CRL_MODE0;
    GPIOA->CRL &= ~GPIO_CRL_CNF0_1;
    GPIOA->CRL |= GPIO_CRL_CNF0_0;
}

/**
 * @brief      输出红外循迹模块检测结果 白线-1 黑线-0
 * @param      void 无
 * @return     uint8_t
 * @example    uint8_t Res = IR_Track_Detect();
 * @attention  
 */
uint8_t IR_Track_Detect(void)
{
    return (GPIOA->IDR & GPIO_IDR_IDR0) ? WHITE : BLACK;
}

