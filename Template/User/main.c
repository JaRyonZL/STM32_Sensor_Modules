#include "usart.h"
#include <math.h>
#include "Delay.h"


int main(void)
{
	// 初始化
	USART_Init();

	// printf
	double t;
	

	// 4. 死循环保持状态
	while(1)
	{		
		t += 0.1;
		printf("d: %lf, %lf\n", sin(t), sin(2 * t));
		Delay_ms(100);
	}
}
