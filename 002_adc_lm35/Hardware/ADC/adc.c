/*
 * @Description:
 * @version:
 * @Author: BreezeJuvenile
 * @Date: 2025-03-15 10:22:51
 * @LastEditors: Please set LastEditors
 * @LastEditTime: 2025-10-08 19:19:32
 */
#include "adc.h"

// 初始化
void ADC1_Init(void)
{
    // 1. 开启时钟
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN; // ★修改：增加GPIOA时钟使能
    // 分频：6分频 12MHz
    RCC->CFGR |= RCC_CFGR_ADCPRE_1;
    RCC->CFGR &= ~RCC_CFGR_ADCPRE_0;

    // 2. GPIO工作模式：模拟输入 MODE-00 CNF-00
    GPIOA->CRL &= ~(GPIO_CRL_MODE0 | GPIO_CRL_CNF0); // ★修改：原为MODE1/CNF1 -> 改为MODE0/CNF0（PA0）

    // 3. ADC配置
    // 3.1 工作模式-禁止扫描
    ADC1->CR1 &= ~ADC_CR1_SCAN;

    // 3.2 转换模式：连续转换（单通道循环）
    ADC1->CR2 |= ADC_CR2_CONT;

    // 3.3 数据对齐-右对齐
    ADC1->CR2 &= ~ADC_CR2_ALIGN;

    // 3.4 通道采样时间：7.5周期
    ADC1->SMPR2 |= ADC_SMPR2_SMP0_0; // ★修改：原为SMP1 -> 改为SMP0（通道0）
    ADC1->SMPR2 &= ~(ADC_SMPR2_SMP0_2 | ADC_SMPR2_SMP0_1);

    // 3.5 规则通道组序列配置
    // 3.5.1 序列长度：1 L-0000
    ADC1->SQR1 &= ~ADC_SQR1_L;

    // 3.5.2 序列转换位置：sq1 通道为0
    ADC1->SQR3 &= ~ADC_SQR3_SQ1; // ★修改：清空原设置
    ADC1->SQR3 |= (0 << 0);      // ★修改：原为(10 << 0)，改为通道0（PA0）

    // 3.6 选择规则通道转换模式：软件触发-EXTSEL-111
    ADC1->CR2 |= ADC_CR2_EXTTRIG;
    ADC1->CR2 |= ADC_CR2_EXTSEL;
}

// 开启转换
void ADC1_StartConvert(void)
{
    // 1. 上电唤醒
    ADC1->CR2 |= ADC_CR2_ADON;

    // 2. AD校准
    ADC1->CR2 |= ADC_CR2_CAL;

    // 轮询判断校准是否完毕，完成则清除
    while (ADC1->CR2 & ADC_CR2_CAL)
    {
    }

    // 3. 启动转换
    ADC1->CR2 |= ADC_CR2_SWSTART;

    // 4. 判断是否转换完成 EOC置位
    while ((ADC1->SR & ADC_SR_EOC) == 0)
    {
    }
}

// 输出ADC原始值
uint16_t ADC1_GetVal(void)
{
    return (uint16_t)ADC1->DR;
}

double ADC1_GetVol(void)
{
    uint16_t raw = (uint16_t)ADC1->DR; // ★修改：先读取DR一次
    return (double)raw * 3.3 / 4095.0; // ★修改：改为浮点除法，ADC范围0~4095
}
