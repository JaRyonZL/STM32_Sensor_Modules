/*
 * @Descripttion: DS1302实时时钟驱动与OLED显示实时获取时间
 * @Author: JaRyon
 * @version: v1.0
 * @Date: 2025-10-19 10:51:55
 */
#include "stm32f10x.h"
#include "ds1302.h"
#include "oled.h"

void UI_First(void);

int main(void)
{
	// 初始化
	OLED_Init();
	OLED_ClearAll();
	DS1302_Init();
	DS1302_SetTime();

	while (1)
	{
		UI_First();
		OLED_Update();
	}
}

// 默认UI
void UI_First(void)
{
	DS1302_GetTime();

	// 年份
	OLED_ShowDecNum(0, 0, Time[YEAR] + 2000, 4, 6);
	OLED_ShowChar(24, 0, '/', 6);
	OLED_ShowDecNum(30, 0, Time[MONTH], 2, 6);
	OLED_ShowChar(42, 0, '/', 6);
	OLED_ShowDecNum(48, 0, Time[DATE], 2, 6);

	// 时间
	OLED_ShowDecNum(15, 15, Time[HOUR], 2, 12);
	OLED_ShowChar(39, 15, ':', 12);
	OLED_ShowDecNum(51, 15, Time[MINUTE], 2, 12);
	OLED_ShowChar(75, 15, ':', 12);
	OLED_ShowDecNum(87, 15, Time[SECOND], 2, 12);

	// OLED_ShowChinese(0+offset,47,"菜单");
	// OLED_ShowChinese(95+offset,47,"设置");
}


