/*
 * @Descripttion:
 * @Author: JaRyon
 * @version:
 * @Date: 2025-10-13 19:06:43
 */
#include "max30102.h"
#include <math.h>

// 全局变量：存储历史数据用于滤波和峰值检测
#define HISTORY_SIZE 32  // 历史数据缓存大小
static uint32_t red_history[HISTORY_SIZE] = {0};  // 红光历史数据
static uint32_t ir_history[HISTORY_SIZE] = {0};   // 红外光历史数据
static uint8_t history_idx = 0;                   // 历史数据索引

// 心率计算相关参数
static uint32_t peak_times[10] = {0};  // 存储峰值出现的时间（ms）
static uint8_t peak_count = 0;         // 峰值数量
static uint32_t last_peak_time = 0;    // 上一个峰值的时间
static uint8_t hr_valid = 0;           // 心率有效性标志

// 血氧计算相关参数
static float ratio_avg = 0.0f;         // 红光/红外光比值的平均值
static uint8_t spo2_valid = 0;         // 血氧有效性标志

uint8_t isTriINT = 0;

/**
 * @brief      MAX30102初始化
 * @param      void 无
 * @return     void 无
 * @example    MAX30102_Init();
 * @attention  无
 */
void MAX30102_Init(void)
{
	// 1. 中断端口配置 PA0 上拉输入
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

	GPIOA->CRL &= ~GPIO_CRL_MODE0;
	GPIOA->CRL |= GPIO_CRL_CNF0_1;
	GPIOA->CRL &= ~GPIO_CRL_CNF0_0;
	// 默认拉高
	GPIOA->ODR |= GPIO_ODR_ODR0;

	// 2. 外部中断配置
	// 2.1 AFIO复用选择
	AFIO->EXTICR[0] |= AFIO_EXTICR1_EXTI0_PA;
	// 2.2 边沿检测 高电平->低电平 下降沿
	EXTI->FTSR |= EXTI_FTSR_TR0;
	// 2.3 中断屏蔽，不需要
	EXTI->IMR |= EXTI_IMR_MR0;
	
	// 3. NVIC配置
	NVIC_SetPriorityGrouping(3);
	NVIC_SetPriority(EXTI0_IRQn, 3);
	NVIC_EnableIRQ(EXTI0_IRQn);

	// 4. I2C初始化
	MAX30102_I2C_Init();
}

/**
 * @brief      向MAX30102写入一字节数据
 * @param      uint8_t byte 待写入的一字节数据
 * @param      uint8_t regAddr 寄存器地址
 * @return     void
 * @example    MAX30102_WriteByte(byte, slaveAddr, regAddr);
 * @attention  暂无
 */
void MAX30102_WriteByte(uint8_t byte, uint8_t regAddr)
{
	// 1. 发送起始信号
	MAX30102_I2C_Start();

	// 2. 发送从机地址（写入）
	MAX30102_I2C_SendByte(W_ADDR);
	MAX30102_I2C_Wait4Ack(); // 等待MAX30102响应

	// 3. 继续发送寄存器地址
	MAX30102_I2C_SendByte(regAddr);
	MAX30102_I2C_Wait4Ack(); // 等待MAX30102响应

	// 4. 发送数据
	MAX30102_I2C_SendByte(byte);
	MAX30102_I2C_Wait4Ack(); // 等待MAX30102响应

	// 5. 结束通信，发出停止信号
	MAX30102_I2C_Stop();
}

/**
 * @brief      向MAX30102读取一字节数据
 * @param      uint8_t regAddr 寄存器地址
 * @return     uint8_t 读取到的数据
 * @example    uint8_t MAX30102_ReadByte(slaveAddr, regAddr);
 * @attention  假写真读
 */
uint8_t MAX30102_ReadByte(uint8_t regAddr)
{
	uint8_t data = 0x00;

	// 1. 发送起始信号
	MAX30102_I2C_Start();

	// 2. 发送从机地址（写入）
	MAX30102_I2C_SendByte(W_ADDR);
	MAX30102_I2C_Wait4Ack(); // 等待MAX30102响应

	// 3. 继续发送寄存器地址
	MAX30102_I2C_SendByte(regAddr);
	MAX30102_I2C_Wait4Ack(); // 等待MAX30102响应

	/* 真读 */
	// 4. 再次发送从机地址（读取）
	MAX30102_I2C_SendByte(R_ADDR);
	MAX30102_I2C_Wait4Ack(); // 等待MAX30102响应

	// 5. 读取从机数据
	data = MAX30102_I2C_ReadByte();
	MAX30102_I2C_Nack(); // 读取到后向从机发送非应答

	// 6. 发送停止信号，结束通信
	MAX30102_I2C_Stop();

	return data;
}

/**
 * @brief      向MAX30102读取多字节数据
 * @param      uint8_t regAddr 待读取数据所在寄存器地址
 * @param      uint8_t *bytes  待读取的多字节数据缓冲区
 * @param      uint8_t size    待读取数据字节数
 * @return     void
 * @example    MAX30102_ReadBytes(regAddr, buffer, size);
 * @attention
 */
void MAX30102_ReadBytes(uint8_t regAddr, uint8_t *bytes, uint8_t size)
{
	// 1. 发送起始信号
	MAX30102_I2C_Start();

	// 2. 发送从机地址（写入）
	MAX30102_I2C_SendByte(W_ADDR);
	MAX30102_I2C_Wait4Ack(); // 等待MAX30102响应

	// 3. 继续发送寄存器地址
	MAX30102_I2C_SendByte(regAddr);
	MAX30102_I2C_Wait4Ack();

	/* 真读 */
	// 4. 再次发送从机地址（读取）
	MAX30102_I2C_SendByte(R_ADDR);
	MAX30102_I2C_Wait4Ack();

	// 5. 读取从机数据
	for (uint8_t i = 0; i < size; i++)
	{
		bytes[i] = MAX30102_I2C_ReadByte();
		if (i == size - 1)
		{
			MAX30102_I2C_Nack(); // 读取完成后主机发送非应答响应
		}
		else
		{
			MAX30102_I2C_Ack();
		}
	}

	// 6. 发送停止信号，结束通信
	MAX30102_I2C_Stop();
}


/**
 * @brief      获取中断状态寄存器数值
 * @param      uint8_t INTRegAddr 中断状态寄存器地址
 * @return     uint8_t 获取的寄存器数值
 * @example    uint8_t intState1 = MAX30102_GetINTRegVal(0x00);
 * @attention  
 */
uint8_t MAX30102_GetINTRegVal(uint8_t INTRegAddr)
{
	uint8_t regVal = 0x00;
	switch (INTRegAddr)
	{
	case 0x00:
		regVal = MAX30102_ReadByte(0x00);
		break;
	case 0x01:
		regVal = MAX30102_ReadByte(0x01);
		break;
	default:
		break;
	}
	
	return regVal;
}


// 读取FIFO缓冲区数据
void MAX30102_ReadFIFO(uint32_t *fifo_IRData, uint32_t *fifoLEDData, uint8_t *sampCount)
{
	uint8_t readPtr, writePtr;
	uint8_t sampleData[6];

	// 读取FIFO读写指针，计算有效样本数
    writePtr = MAX30102_ReadByte(0x04); 
    readPtr = MAX30102_ReadByte(0x06);   
    *sampCount = (writePtr - readPtr + 32) % 32;  // 32为FIFO深度

	// 读取每个样本的RED和IR数据
    for(uint8_t i = 0; i < *sampCount; i++)
    {
        // 连续读取6字节（RED 3字节 + IR 3字节）
        MAX30102_ReadBytes(0x07, sampleData, 6);  // 0x07:FIFO数据寄存器

        // 解析RED数据（18位，左对齐，右移6位取有效位）
        fifoLEDData[i] = ((uint32_t)sampleData[0] << 16) | ((uint32_t)sampleData[1] << 8) | sampleData[2];
        fifoLEDData[i] >>= 6;

        // 解析IR数据
        fifo_IRData[i] = ((uint32_t)sampleData[3] << 16) | ((uint32_t)sampleData[4] << 8) | sampleData[5];
        fifo_IRData[i] >>= 6;
    }

    // 清除中断1标志（读取状态寄存器自动清除）
    MAX30102_ReadByte(0x00); 
}

/**
 * @brief  滑动平均滤波（降低高频噪声）
 * @param  new_data：新采集的数据
 * @param  history：历史数据缓存
 * @return 滤波后的数据
 */
uint32_t MovingAverageFilter(uint32_t new_data, uint32_t *history)
{
    uint64_t sum = 0;
    // 更新历史数据（覆盖最旧的数据）
    history[history_idx] = new_data;
    history_idx = (history_idx + 1) % HISTORY_SIZE;
    // 计算平均值
    for(uint8_t i = 0; i < HISTORY_SIZE; i++)
    {
        sum += history[i];
    }
    return (uint32_t)(sum / HISTORY_SIZE);
}


/**
 * @brief  峰值检测（识别脉搏波形的波峰）
 * @param  filtered_data：滤波后的红光数据
 * @param  current_time：当前时间（ms）
 * @return 1-检测到峰值，0-未检测到
 */
uint8_t DetectPeak(uint32_t filtered_data, uint32_t current_time)
{
    // 简单阈值法：超过历史平均值的1.2倍，且间隔超过300ms（避免误判）
    static uint32_t history_avg = 0;
    uint8_t is_peak = 0;

    // 计算历史平均值（前10个数据）
    uint64_t sum = 0;
    for(uint8_t i = 0; i < 10; i++)
    {
        uint8_t idx = (history_idx + HISTORY_SIZE - 1 - i) % HISTORY_SIZE;
        sum += red_history[idx];
    }
    history_avg = sum / 10;

    // 峰值条件：当前值 > 历史平均值*1.2，且与上一个峰值间隔>300ms
    if(filtered_data > history_avg * 1.2f && (current_time - last_peak_time) > 300)
    {
        is_peak = 1;
        last_peak_time = current_time;
        // 存储峰值时间（用于计算心率）
        peak_times[peak_count % 10] = current_time;
        peak_count++;
    }
    return is_peak;
}


/**
 * @brief  计算心率（基于峰值间隔时间）
 * @return 心率值（BPM），0-无效
 */
uint8_t CalculateHR(void)
{
    if(peak_count < 2) return 0;  // 至少需要2个峰值

    // 取最近5个峰值间隔的平均值
    uint8_t calc_count = (peak_count > 5) ? 5 : peak_count;
    uint32_t total_interval = 0;

    for(uint8_t i = 1; i < calc_count; i++)
    {
        uint8_t idx1 = (peak_count - i) % 10;
        uint8_t idx2 = (peak_count - i - 1) % 10;
        total_interval += peak_times[idx1] - peak_times[idx2];
    }

    uint32_t avg_interval = total_interval / (calc_count - 1);  // 平均间隔（ms）
    if(avg_interval < 300 || avg_interval > 1500)  // 正常心率范围：40-200 BPM
    {
        hr_valid = 0;
        return 0;
    }

    hr_valid = 1;
    return (uint8_t)(60000 / avg_interval);  // 转换为BPM（60秒/间隔秒数）
}


/**
 * @brief  计算血氧饱和度（基于红光/红外光比值）
 * @param  red：滤波后的红光数据
 * @param  ir：滤波后的红外光数据
 * @return 血氧值（%），0-无效
 */
uint8_t CalculateSpO2(uint32_t red, uint32_t ir)
{
    if(ir == 0) return 0;  // 避免除零错误

    // 计算AC/DC比值（AC：波动成分，DC：直流成分）
    static uint32_t red_dc = 0, ir_dc = 0;
    const float alpha = 0.95f;  // 指数平滑系数（提取DC成分）
    red_dc = alpha * red_dc + (1 - alpha) * red;  // 平滑后的DC成分
    ir_dc = alpha * ir_dc + (1 - alpha) * ir;

    uint32_t red_ac = fabs((int32_t)(red - red_dc));  // 波动成分（绝对值）
    uint32_t ir_ac = fabs((int32_t)(ir - ir_dc));

    if(red_dc == 0 || ir_dc == 0) return 0;

    // 计算比值 R = (AC_RED/DC_RED) / (AC_IR/DC_IR)
    float ratio = (float)red_ac / red_dc / ((float)ir_ac / ir_dc);

    // 滑动平均比值（降低波动）
    static float ratio_history[10] = {0};
    static uint8_t ratio_idx = 0;
    ratio_history[ratio_idx] = ratio;
    ratio_idx = (ratio_idx + 1) % 10;

    float sum_ratio = 0;
    for(uint8_t i = 0; i < 10; i++) sum_ratio += ratio_history[i];
    ratio_avg = sum_ratio / 10;

    // 标准公式：基于MAXIM官方文档的经验公式（需根据实际校准调整）
    float spo2_val = -45.06f * ratio_avg * ratio_avg + 30.354f * ratio_avg + 94.845f;
    uint8_t spo2 = (uint8_t)(spo2_val + 0.5f);  // 四舍五入

    // 血氧范围校验（正常90-100%）
    if(spo2 < 90 || spo2 > 100)
    {
        spo2_valid = 0;
        return 0;
    }

    spo2_valid = 1;
    return spo2;
}


/**
 * @brief  简化版心率血氧算法（整合滤波、峰值检测和计算）
 * @param  无（使用全局变量red_data和ir_data）
 * @return 无（结果存储在全局变量hr和spo2中）
 */
void SimpleAlgorithm(uint32_t *fifo_IRData, uint32_t *fifoLEDData, uint8_t *sampCount)
{
    // 1. 取最新的一组数据（FIFO中最后一个样本）
    uint32_t red_raw = fifoLEDData[*sampCount - 1];
    uint32_t ir_raw = fifo_IRData[*sampCount - 1];

    // 2. 滑动平均滤波
    uint32_t red_filtered = MovingAverageFilter(red_raw, red_history);
    uint32_t ir_filtered = MovingAverageFilter(ir_raw, ir_history);

    // 3. 峰值检测（基于红光信号）
    uint32_t current_time = GetTick();  // 获取当前时间（ms，需HAL库支持）
    DetectPeak(red_filtered, current_time);

    // 4. 计算心率和血氧
    extern uint8_t hr, spo2;  // 引用全局变量
    hr = CalculateHR();
    spo2 = CalculateSpO2(red_filtered, ir_filtered);

    // 5. 无效值处理（显示上一次有效结果）
    static uint8_t last_hr = 0, last_spo2 = 0;
    if(hr_valid == 0) hr = last_hr;
    else last_hr = hr;

    if(spo2_valid == 0) spo2 = last_spo2;
    else last_spo2 = spo2;
}


// 中断处理程序 PA0
void EXTI0_IRQHandler(void)
{
	// 清除中断标志位
	EXTI->PR |= EXTI_PR_PR0;

	// PA0下降沿至低电平时执行
	if ((GPIOA->IDR & GPIO_IDR_IDR0) == 0)
	{
		// MAX30102中断触发，标志位置位
		isTriINT = 1;
	}
	
}
