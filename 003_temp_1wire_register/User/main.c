/*
 * @Descripttion: 串口输出DS18B20温度传感器数据(寄存器方式)
 * @Author: JaRyon
 * @version: v1.0
 * @Date: 2025-10-09 11:33:28
 */
#include "ds18b20.h"
#include "usart.h"

int main(void)
{
	float temperature;
	USART_Init();
	OneWire_Init();

	while (1)
	{
		if (DS18B20_StartConvT(&temperature) == DETECTED)
			printf("Temperature: %.2f C\n", temperature);
		else
			printf("No detect DS18B20 Device!\n");
		Delay_ms(500);
	}
}
