/*
 * @Description: 
 * @version: 
 * @Author: BreezeJuvenile
 * @Date: 2025-03-10 19:31:50
 * @LastEditors: BreezeJuvenile
 * @LastEditTime: 2025-03-15 11:35:54
 */
#include "dma1.h"

// 初始化
void DMA1_Init(void)
{
    // 1. 开启时钟
    RCC->AHBENR |= RCC_AHBENR_DMA1EN;

    // 2. DMA配置
    // 2.1 设置数据传输方向：从外设读，MEM2MEM
    DMA1_Channel1->CCR |= DMA_CCR1_MEM2MEM;
    DMA1_Channel1->CCR &= ~DMA_CCR1_DIR;

    // 2.2 设置数据传输宽度：8位
    DMA1_Channel1->CCR &= ~DMA_CCR1_MSIZE;
    DMA1_Channel1->CCR &= ~DMA_CCR1_PSIZE;

    // 2.3 地址增量模式
    DMA1_Channel1->CCR |= DMA_CCR1_MINC;
    DMA1_Channel1->CCR |= DMA_CCR1_PINC;

    // 2.4 开启数据传输完成中断标志
    DMA1_Channel1->CCR |= DMA_CCR1_TCIE;

    // 3. NVIC配置
    NVIC_SetPriorityGrouping(3);
    NVIC_SetPriority(DMA1_Channel1_IRQn, 2);
    NVIC_EnableIRQ(DMA1_Channel1_IRQn);    
}

// 数据传输
void DMA1_TransmitData(uint32_t srcAddr, uint32_t desAddr, uint8_t dataLen)
{
    // 1. 数据传输源和目标地址
    DMA1_Channel1->CMAR = desAddr;
    DMA1_Channel1->CPAR = srcAddr;

    // 2. 数据传输量
    DMA1_Channel1->CNDTR = dataLen;

    // 3. 开启DMA1通道
    DMA1_Channel1->CCR |= DMA_CCR1_EN;
}

// 中断处理程序
void DMA1_Channel1_IRQHandler(void)
{
    // 判断传输完成中断标志位
    if (DMA1->ISR & DMA_ISR_TCIF1)
    {
        // 清除传输完成标志位
        DMA1->IFCR |= DMA_IFCR_CTCIF1;

        // 关闭DMA1通道
        DMA1_Channel1->CCR &= ~DMA_CCR1_EN;

        // 完成标志置位
        //isFinished = 1;
    }
    
}

