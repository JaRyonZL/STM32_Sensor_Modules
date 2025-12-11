#include "tim2.h"

static uint32_t Tick = 0;

void TIM2_Init(void)
{
    // 1. 开启时钟
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

    // 2. 设置预分频值 1us计数
    TIM2->PSC = 72 - 1;
    // 3. 设置自动重装载值 1ms中断
    TIM2->ARR = 1000 - 1;
    // 4. 开启定时器中断
    TIM2->DIER |= TIM_DIER_UIE;

    // 5. NVIC配置
    // 5.1 设置优先级组分配
    NVIC_SetPriorityGrouping(3);
    // 5.2 设置各优先级值
    NVIC_SetPriority(TIM2_IRQn, 2);
    // 5.3 使能NVIC
    NVIC_EnableIRQ(TIM2_IRQn);

    // 6. 使能定时器
    TIM2->CR1 |= TIM_CR1_CEN;
}

uint32_t TIM2_GetTick(void)
{
    return Tick;
}


// 中断处理程序
void TIM2_IRQHandler(void)
{
    static uint32_t count = 0;
    // 清除中断标志位
    TIM2->SR &= ~TIM_SR_UIF;
    Tick++;

    if (count >= 5)
    {
        count = 0;
        // 更新读取六轴数据
        MPU6050_Update();
        MPU6050_GyroCalc();
        MPU6050_AccelCalc();
        MPU6050_CompFiliter();
    }
    count++;
    
}
