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
#include "PID.h"
#include "AD.h"

#define CENTER_ANGLE 2048 // 摆杆中心角度值
#define CENTER_RANGE 500  // 摆杆偏离中心范围

uint8_t KeyNum;

uint8_t RunState;
uint16_t Angle;

int main(void)
{
	OLED_Init();
	LED_Init();
	Key_Init();
	Motor_Init();
	Encoder_Init();
	RP_Init();
	Serial_Init();
	AD_Init();

	Timer_Init();

	while (1)
	{
		KeyNum = Key_GetNum();
		if (KeyNum == 1) //  控制倒立摆启停
		{
			RunState = !RunState;
		}

		if(RunState)
		{
			LED_ON();
		}
		else
		{
			LED_OFF();
		}

		OLED_Printf(0, 0, OLED_8X16, "Angle:%04d", Angle);
		OLED_Update();
	}
}

void TIM1_UP_IRQHandler(void)
{

	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		Key_Tick();

		Angle = AD_GetValue();
		if (!(Angle > CENTER_ANGLE - CENTER_RANGE && Angle < CENTER_ANGLE + CENTER_RANGE))
		{
			RunState = 0;
		}

		if (RunState)
		{

			// TODO
		}
		else
		{
			Motor_SetPWM(0);
		}

		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
}
