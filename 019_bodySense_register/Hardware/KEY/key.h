#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"
#include "Delay.h"
#include "LED.h"

// 按键实现只需要初始化  对于中断处理程序的编写有他自己默认的地方，我们只需要完善代码内容即可
void Key_Init(void);

#endif
