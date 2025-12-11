#ifndef __BUZZERDATA_H
#define __BUZZERDATA_H

#include "stm32f10x.h"

#define SPEED 600

// 频率对应索引
#define P 	0
#define L1  1
#define L1_ 2
#define L2  3
#define L2_ 4
#define L3  5
#define L4  6
#define L4_ 7
#define L5  8
#define L5_ 9
#define L6  10
#define L6_ 11
#define L7  12
#define M1  13
#define M1_ 14
#define M2  15
#define M2_ 16
#define M3  17
#define M4  18
#define M4_ 19
#define M5  20
#define M5_ 21
#define M6  22
#define M6_ 23
#define M7  24
#define H1  25
#define H1_ 26
#define H2  27
#define H2_ 28
#define H3  29
#define H4  30
#define H4_ 31
#define H5  32
#define H5_ 33
#define H6  34
#define H6_ 35
#define H7  36

// C调 0为休止符
extern uint32_t Buzzer_FreqTable[];
// 十年人间高潮
extern uint8_t Music1[];

extern uint8_t Music2[];
extern uint8_t Music3[];


#endif
