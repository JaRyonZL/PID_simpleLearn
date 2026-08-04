/*
 * @Author: JaRyon
 * @Date: 2026-08-03 19:20:50
 * @Email: jaryonzl@163.com
 */
#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "LED.h"
#include "Timer.h"
#include "Key.h"
#include "RP.h"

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
// int main(void)
// {
// 	LED_Init();

// 	while(1)
// 	{
// 		LED_ON();
// 		Delay_ms(500);
// 		LED_OFF();
// 		Delay_ms(500);
// 		LED_Turn();
// 		Delay_ms(500);
// 		LED_Turn();
// 		Delay_ms(500);
// 	}
// }

/* 定时器中断和非阻塞式按键测试 */
// uint32_t Num;
// uint32_t i;
// uint8_t KeyNum;

// int main(void)
// {
// 	OLED_Init();
// 	Key_Init();
// 	Timer_Init();

// 	while (1)
// 	{
// 		KeyNum = Key_GetNum();
// 		if (KeyNum == 1)
// 		{
// 			// 自增1
// 			i++;
// 		}
// 		else if (KeyNum == 2)
// 		{
// 			// 自减1
// 			i--;
// 		}
// 		else if (KeyNum == 3)
// 		{
// 			// 自增10
// 			i += 10;
// 		}
// 		else if (KeyNum == 4)
// 		{
// 			// 自减10
// 			i -= 10;
// 		}

// 		OLED_Printf(0, 0, OLED_8X16, "%05d", Num);
// 		OLED_Printf(0, 16, OLED_8X16, "%05d", i);
// 		OLED_Update();
// 	}
// }

// void TIM1_UP_IRQHandler(void)
// {
// 	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
// 	{
// 		Num++;
// 		Key_Tick();
// 		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
// 	}
// }


/*电位器测试*/
int main(void)
{
	OLED_Init();
	RP_Init();

	while(1)
	{
		OLED_Printf(0, 0, OLED_8X16, "RP1: %04d", RP_GetValue(1));
		OLED_Printf(0, 16, OLED_8X16, "RP2: %04d", RP_GetValue(2));
		OLED_Printf(0, 32, OLED_8X16, "RP3: %04d", RP_GetValue(3));
		OLED_Printf(0, 48, OLED_8X16, "RP4: %04d", RP_GetValue(4));

		OLED_Update();
	}
}
