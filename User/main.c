/*
 * @Author: JaRyon
 * @Date: 2026-08-03 19:20:50
 * @Email: jaryonzl@163.com
 */
#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "LED.h"

/* OLED测试 */
// int main(void)
// {
// 	OLED_Init();
	
// 	OLED_ShowString(0,0,"Hello,世界。", OLED_8X16);
//     OLED_ShowFloatNum(0,16,12.345, 2, 3, OLED_8X16);
//     OLED_Printf(0,32,OLED_8X16, "Num: %d", 666);
	
//     OLED_Update();
    
// 	while (1)
// 	{
		
// 	}
// }

/*LED测试*/
int main(void)
{
	LED_Init();

	while(1)
	{
		LED_ON();
		Delay_ms(500);
		LED_OFF();
		Delay_ms(500);
		LED_Turn();
		Delay_ms(500);
		LED_Turn();
		Delay_ms(500);
	}
}

