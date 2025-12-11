/*
 * @Descripttion: 双轴摇杆驱动文件(.c)
 * @Author: JaRyon
 * @version: 
 * @Date: 2025-11-07 18:44:51
 */
#include "joystick.h"

/**
 * @brief      双轴摇杆初始化
 * @param      void 无
 * @return     void
 * @example    Joystick_Init();
 * @attention
 */
void Joystick_Init(void)
{
    // 1. 开启时钟
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    // 分频：6分频 12MHz
    RCC->CFGR |= RCC_CFGR_ADCPRE_1;
    RCC->CFGR &= ~RCC_CFGR_ADCPRE_0;

    // 2. GPIO工作模式
    // 2.1 PA2 上拉输入 mode-00 cnf-10
    GPIOA->CRL &= ~GPIO_CRL_MODE2;
    GPIOA->CRL |= GPIO_CRL_CNF2_1;
    GPIOA->CRL &= ~GPIO_CRL_CNF2_0;
    GPIOA->BSRR |= GPIO_BSRR_BS2;
    // 2.2 PA0 1 模拟输入 MODE-00 CNF-00
    GPIOA->CRL &= ~(GPIO_CRL_MODE0 | GPIO_CRL_CNF0);
    GPIOA->CRL &= ~(GPIO_CRL_MODE1 | GPIO_CRL_CNF1);

    // 3. ADC配置
    // 3.1 工作模式-禁止扫描
    ADC1->CR1 &= ~ADC_CR1_SCAN;

    // 3.2 转换模式：禁止连续转换（单通道读取一次）
    ADC1->CR2 &= ~ADC_CR2_CONT;

    // 3.3 数据对齐-右对齐
    ADC1->CR2 &= ~ADC_CR2_ALIGN;

    // 3.4 通道采样时间：7.5周期
    ADC1->SMPR2 |= ADC_SMPR2_SMP0_0;
    ADC1->SMPR2 |= ADC_SMPR2_SMP1_0;
    ADC1->SMPR2 &= ~(ADC_SMPR2_SMP0_2 | ADC_SMPR2_SMP0_1);
    ADC1->SMPR2 &= ~(ADC_SMPR2_SMP1_2 | ADC_SMPR2_SMP1_1);

    // 3.5 规则通道组序列配置
    // 3.5.1 序列长度：2个通道（L = 1 => 表示2个）
    ADC1->SQR1 &= ~ADC_SQR1_L;
    ADC1->SQR1 |= (1 << 20);

    // 3.5.2 序列转换位置：sq1-通道0 sq2-通道1
    ADC1->SQR3 &= ~(ADC_SQR3_SQ1 | ADC_SQR3_SQ2);
    ADC1->SQR3 |= (0 << 0);
    ADC1->SQR3 |= (1 << 5);

    // 3.6 选择规则通道转换模式：软件触发-EXTSEL-111
    ADC1->CR2 |= ADC_CR2_EXTTRIG;
    ADC1->CR2 |= ADC_CR2_EXTSEL;
}

/**
 * @brief      开始转换摇杆变化XY数值
 * @param      void 无
 * @return     void
 * @example    Joystick_ConvXY();
 * @attention  
 */
void Joystick_ConvXY(void)
{
    // 1. 上电唤醒
    ADC1->CR2 |= ADC_CR2_ADON;
    // 2. AD校准
    ADC1->CR2 |= ADC_CR2_CAL;

    // 轮询判断校准是否完毕，完成则清除
    while (ADC1->CR2 & ADC_CR2_CAL)
    {}
}

/**
 * @brief      读取ADC通道对应的转换数值
 * @param      uint8_t ch
 * @return     uint32_t
 * @example    Joystick_ReadChannel(0);
 * @attention  
 */
static uint32_t Joystick_ReadChannel(uint8_t ch)
{
    ADC1->SQR3 = ch;                    // 选择通道
    ADC1->CR2 |= ADC_CR2_SWSTART;       // 软件触发
    while ((ADC1->SR & ADC_SR_EOC) == 0);  // 等待完成
    return ADC1->DR;
}

/**
 * @brief      获取转换得到的摇杆X值
 * @param      void
 * @return     uint32_t
 * @example    res_x = Joystick_GetX();
 * @attention  
 */
uint32_t Joystick_GetX(void)
{
    return Joystick_ReadChannel(0);
}

/**
 * @brief      获取转换得到的摇杆Y值
 * @param      void
 * @return     uint32_t
 * @example    res_y = Joystick_GetY();
 * @attention  
 */
uint32_t Joystick_GetY(void)
{
    return Joystick_ReadChannel(1);    
}

/**
 * @brief      获取双轴摇杆按键状态
 * @param      void
 * @return     uint8_t 返回的按键状态
 * @example    SW_State = Joystick_GetSW();
 * @attention  
 */
uint8_t Joystick_GetSW(void)
{
    static uint8_t stableState = 1; // 稳定时的状态，默认未按下
    static uint32_t lastChangeTime = 0;  // 上一次状态变化所处时间
    static uint8_t lastState = 1; // 上一次按键的状态

    // 获取当前按键状态
    uint32_t currentState = (GPIOA->IDR & GPIO_IDR_IDR2) ? 1 : 0;

    // 按键状态出现变化
    if (currentState != lastState)
    {
        // 时间更新，准备消抖处理
        lastChangeTime = Systick_GetTick();
        // 更新按键状态
        lastState = currentState;
    }

    // 消抖处理
    if (Systick_GetTick() - lastChangeTime >= 10000)
    {
        // 此时认为抖动消除，将当前所处状态作为稳定按键状态
        stableState = currentState;
    }
    
    return stableState;
}
