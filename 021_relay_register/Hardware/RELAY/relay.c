/*
 * @Descripttion: 5V继电器驱动文件(.c)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-04 16:08:19
 */
#include "relay.h"

/**
 * @brief      继电器输入端口初始化
 * @param      void 无
 * @return     void
 * @example    Relay_Init();
 * @attention  
 */
void Relay_Init(void)
{
    // 1. 时钟配置
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    // 2. 端口配置 PA0 通用推挽输出
    GPIOA->CRL |= GPIO_CRL_MODE0;
    GPIOA->CRL &= ~GPIO_CRL_CNF0;
    // 3. 默认拉高，常闭
    GPIOA->BSRR |= GPIO_BSRR_BS0;
}

/**
 * @brief      继电器开启(置常开)
 * @param      void 无
 * @return     void
 * @example    Relay_On();
 * @attention  这是低电平触发，若为高电平触发则改为拉高IN对应端口
 */
void Relay_On(void)
{
    GPIOA->BRR |= GPIO_BRR_BR0;
}

/**
 * @brief      继电器关闭(置常闭)
 * @param      void 无
 * @return     void
 * @example    Relay_Off();
 * @attention  
 */
void Relay_Off(void)
{
    GPIOA->BSRR |= GPIO_BSRR_BS0;
}

