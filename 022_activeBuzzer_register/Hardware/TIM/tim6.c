/*
 * @Description: 
 * @version: 
 * @Author: BreezeJuvenile
 * @Date: 2025-04-17 22:46:11
 * @LastEditors: BreezeJuvenile
 * @LastEditTime: 2025-04-17 23:44:36
 */
#include "tim4.h"


// 定义频率和音乐选择变量
extern uint8_t FreqSelect,MusicSelect;

void TIM4_Init(void)
{
    // 1. 开启时钟
    RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;

    // 2. 设置预分频值：36 0.5us
    TIM4->PSC = 36 - 1;

    // 3. 设置自动重装载值：2 每1us产生更新
    TIM4->ARR = 2 - 1;

    // 4. 开启定时器中断
    TIM4->DIER |= TIM_DIER_UIE;

    // 5. NVIC配置
    // 5.1 设置优先级组分配
    NVIC_SetPriorityGrouping(3);

    // 5.2 设置各优先级值
    NVIC_SetPriority(TIM4_IRQn, 2);

    // 5.3 使能NVIC
    NVIC_EnableIRQ(TIM4_IRQn);

    // 6. 使能定时器
    TIM4->CR1 |= TIM_CR1_CEN;
}

// 中断处理程序
void TIM4_IRQHandler(void)
{
    // 清除中断标志位
    TIM4->SR &= ~TIM_SR_UIF;

	if(Buzzer_FreqTable[FreqSelect])
	{
		// 随音符频率更新重装载值
		TIM4->ARR = 2 * (65535 - Buzzer_FreqTable[FreqSelect]) - 1;    // 中央C
		
        // 每半个频率周期翻转
		BUZZER_Toggle();	
	}


}
