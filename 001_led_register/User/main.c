#include "LED.h"
#include "key.h"

int main(void)
{
	// LED和按键初始化
	LED_Init();
	Key_Init();

	// 4. 死循环保持状态
	while(1)
	{

	}
}
