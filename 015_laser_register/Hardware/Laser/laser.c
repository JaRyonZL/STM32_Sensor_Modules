/*
 * @Descripttion: 激光传感器驱动文件(.c)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-10-30 21:33:18
 */
#include "laser.h"

/**
 * @brief      激光传感器初始化
 * @param      void 无
 * @return     void
 * @example    Laser_Init();
 * @attention  
 */ 
void Laser_Init(void)
{
    // 控制端口的时钟以及端口配置
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    GPIOA->CRL |= GPIO_CRL_MODE0;
    GPIOA->CRL &= ~GPIO_CRL_CNF0;

    // 初始化默认低电平
    GPIOA->ODR &= ~GPIO_ODR_ODR0;
}

/**
 * @brief      启动激光传感器-1
 * @param      void 无
 * @return     void
 * @example    Laser_On();
 * @attention  
 */
void Laser_On(void)
{
    GPIOA->ODR |= GPIO_ODR_ODR0;
}

/**
 * @brief      关闭激光传感器-0
 * @param      void 无
 * @return     void
 * @example    Laser_Off();
 * @attention  
 */
void Laser_Off(void)
{
    GPIOA->ODR &= ~GPIO_ODR_ODR0;
}
