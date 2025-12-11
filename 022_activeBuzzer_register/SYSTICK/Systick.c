/*
 * @Descripttion: 
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-05 18:36:28
 */
#include "Systick.h"

// 计数器（内部调用）
static uint32_t Tick = 0;

/**
 * @brief      系统定时器初始化
 * @param      void 无
 * @return     void
 * @example    Systick_Init();
 * @attention  默认1us一次中断，修改LOAD可改变
 */
void Systick_Init(void)
{
    SysTick->CTRL |= SysTick_CTRL_CLKSOURCE;
    SysTick->LOAD |= 72 - 1;
    SysTick->CTRL |= SysTick_CTRL_TICKINT;
    SysTick->CTRL |= SysTick_CTRL_ENABLE;
}

/**
 * @brief      获取系统定时器计数
 * @param      void 无
 * @return     uint32_t
 * @example    uint32_t tick = Systick_GetTick();
 * @attention  
 */
uint32_t Systick_GetTick(void)
{
    return Tick;
}

// 中断处理函数
void SysTick_Handler(void)
{
    Tick++;
}
