/*
 * @Descripttion: 红外避障模块驱动文件(.c)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-27 19:20:21
 */
#include "ir_obstacle.h"

/**
 * @brief      红外避障模块初始化
 * @param      void 无
 * @return     void
 * @example    IR_Obstacle_Init();
 * @attention  
 */
void IR_Obstacle_Init(void)
{
    // 控制端口的初始化 PA0
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    // 浮空输入 mode-00 cnf-01
    GPIOA->CRL &= ~GPIO_CRL_MODE0;
    GPIOA->CRL &= ~GPIO_CRL_CNF0_1;
    GPIOA->CRL |= GPIO_CRL_CNF0_0;
}

/**
 * @brief      输出红外避障模块检测结果 有障碍-0 无障碍-1
 * @param      void 无
 * @return     uint8_t
 * @example    uint8_t Res = IR_Obstacle_Detect();
 * @attention  
 */
uint8_t IR_Obstacle_Detect(void)
{
    return (GPIOA->IDR & GPIO_IDR_IDR0) ? NOT_OBSTACLE : IS_OBSTACLE;
}

