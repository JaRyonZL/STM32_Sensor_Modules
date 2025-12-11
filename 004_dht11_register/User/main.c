/*
 * @Descripttion: 串口打印DHT11测量的温湿度数据（基于寄存器实现） 
 * @Author: JaRyon
 * @version: v1.0
 * @Date: 2025-10-10 21:56:32
 */
// DHT11对时序要求比较严格，需要严格按照指定时序接收数据
//时序模拟过程中尽可能减少无关指令

/* 引脚定义
		DHT11:
			VCC   --->   3.3/5V
			DATA  --->   PA5
			GND   --->   GND
		CH340:
			5V    --->   5V
			GND   --->   GND
			TX    --->   PA10
			RX    --->   PA9
*/

#include "stm32f10x.h"
#include "usart.h"
#include "dht11.h"

int main(void)
{
	uint8_t DHT11_Data[5] = {0}; // 存储温湿度数据的缓冲区
	uint8_t readRes;			 // 读取结果标志

	USART_Init();
	DHT11_Init();

	while (1)
	{
		// 读取温湿度数据
		readRes = DHT11_GetHumTemp(DHT11_Data);

		if (readRes)
		{
			// 数据读取成功，打印结果
			printf("Read Success!\r\n");
			printf("---------------------\r\n");
			printf("humidity: %d.%d %%RH \r\n", DHT11_Data[0], DHT11_Data[1]);
			printf("temperature: %d.%d C \r\n", DHT11_Data[2], DHT11_Data[3]);
			for (uint8_t i = 0; i < 5; i++)
			{
				printf("DHT11_Data[%d] = %d\n", i, *(DHT11_Data + i));
			}

			printf("CRC: 0x%02X \r\n", DHT11_Data[4]);
		}
		else
		{
			// 数据读取失败
			printf("Check Connected!\r\n");
		}
		printf("---------------------\r\n");

		// 每3秒读取一次
		Delay_ms(3000);
	}
}
