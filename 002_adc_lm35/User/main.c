/*
 * @Descripttion:
 * @Author: JaRyon
 * @version:
 * @Date: 2025-03-15 10:20:42
 */
#include "usart.h"
#include "adc.h"
#include "Delay.h"

int main(void)
{
	// 初始化
	USART_Init();
	ADC1_Init();

	printf("Hello, World!\n");

	// 启动转换
	ADC1_StartConvert();

	// 死循环保持状态
	while (1)
	{
		// 打印转换得到的可调电阻电压
		printf("ADC_Val = %d, voltage = %.2f v, temperature = %.2f\n", ADC1_GetVal(), ADC1_GetVol(), ADC1_GetVol() * 100);
		Delay_ms(800);
	}
}
