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


uint8_t KeyNum;
int16_t PWM;
int16_t Speed;

int main(void)
{
	OLED_Init();
	Key_Init();
	Motor_Init();
	Encoder_Init();
	
	Timer_Init();
	
	while (1)
	{
		KeyNum = Key_GetNum();
		if (KeyNum == 1)
		{
			PWM += 10;
			if (PWM > 100) {PWM = 100;}
		}
		if (KeyNum == 2)
		{
			PWM -= 10;
			if (PWM < -100) {PWM = -100;}
		}
		if (KeyNum == 3)
		{
			PWM = 0;
		}
		
		Motor_SetPWM(PWM);
		
		OLED_Printf(0, 0, OLED_8X16, "PWM:%+04d", PWM);
		OLED_Printf(0, 16, OLED_8X16, "Speed:%+05d", Speed);
		
		OLED_Update();
	}
}

void TIM1_UP_IRQHandler(void)
{
	static uint32_t Count = 0;
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		Key_Tick();

		Count ++;
		if(Count >= 40)	// 40ms获取一次编码器计数值
		{
			Count = 0;

			Speed = Encoder_Get();
		}
		
		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
}

