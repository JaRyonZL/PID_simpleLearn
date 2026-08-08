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
#include "PWM.h"
#include "Motor.h"
#include "Encoder.h"
#include "Serial.h"
#include <math.h>

uint8_t KeyNum;

float Target, Actual, Out;
float Kp, Ki, Kd;
float Error0, Error1, ErrorInt;

int main(void)
{
	OLED_Init();
	Key_Init();
	Motor_Init();
	Encoder_Init();
	RP_Init();
	Serial_Init();

	Timer_Init();

	// OLED_Printf(0, 0, OLED_8X16, "Location Control");
	// OLED_Update();

	while (1)
	{
		KeyNum = Key_GetNum();
		if (KeyNum == 1)
		{
			Out += 1;
		}
		else if(KeyNum == 2)
		{
			Out-=1;
		}
		Motor_SetPWM(Out);
		
		OLED_Printf(0, 0, OLED_8X16, "Out:%+04.0f", Out);
		OLED_Update();

		// Kp = RP_GetValue(1) / 4095.0 * 2;
		// Ki = RP_GetValue(2) / 4095.0 * 2;
		// Kd = RP_GetValue(3) / 4095.0 * 2;
		// Target = RP_GetValue(4) / 4095.0 * 816 - 408.0;

		// OLED_Printf(0, 16, OLED_8X16, "Kp:%4.2f", Kp);
		// OLED_Printf(0, 32, OLED_8X16, "Ki:%4.2f", Ki);
		// OLED_Printf(0, 48, OLED_8X16, "Kd:%4.2f", Kd);

		// OLED_Printf(64, 16, OLED_8X16, "Tar:%+04.0f", Target);
		// OLED_Printf(64, 32, OLED_8X16, "Act:%+04.0f", Actual);
		// OLED_Printf(64, 48, OLED_8X16, "Out:%+04.0f", Out);

		// OLED_Update();

		// Serial_Printf("%f,%f,%f\r\n", Target, Actual, Out);
	}
}

void TIM1_UP_IRQHandler(void)
{
	static uint32_t Count = 0;
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		Key_Tick();

		Count++;
		if (Count >= 40) // 40ms获取一次编码器计数值
		{
			Count = 0;

			// /*获取实际值*/
			// Actual += Encoder_Get();
			// /*计算本次误差与上次误差*/
			// Error1 = Error0;
			// Error0 = Target - Actual;

			// /*误差积分*/
			// if(Ki != 0)
			// {
			// 	ErrorInt += Error0;
			// }
			// else
			// {
			// 	ErrorInt = 0;
			// }

			// /*位置式PID计算*/
			// Out = Kp * Error0 + Ki * ErrorInt + Kd * (Error0 - Error1);
			// /*输出限幅*/
			// if (Out >= 100)
			// {
			// 	Out = 100;
			// }
			// else if (Out <= -100)
			// {
			// 	Out = -100;
			// }
			// /*设置输出值给被控对象*/
			// Motor_SetPWM(Out);
		}

		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
}
