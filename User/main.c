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


int main(void)
{
	OLED_Init();
	Key_Init();
	Motor_Init();
	Encoder_Init();
	RP_Init();
	Serial_Init();
	AD_Init();

	Timer_Init();



	while (1)
	{
		OLED_Printf(0,0,OLED_8X16, "AD:%04d", AD_GetValue());
		OLED_Update();
	}
}

void TIM1_UP_IRQHandler(void)
{

	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		Key_Tick();



		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
}
