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

uint8_t KeyNum;

// 内环定速度
PID_t Inner = {
	.Kp = 0,
	.Ki = 0,
	.Kd = 0,

	.OutMax = 100,
	.OutMin = -100,
};

int main(void)
{
	OLED_Init();
	Key_Init();
	Motor_Init();
	Encoder_Init();
	RP_Init();
	Serial_Init();

	Timer_Init();

	OLED_Printf(0, 0, OLED_8X16, "Speed Control");
	OLED_Update();

	while (1)
	{
		Inner.Kp = RP_GetValue(1) / 4095.0 * 2;
		Inner.Ki = RP_GetValue(2) / 4095.0 * 2;
		Inner.Kd = RP_GetValue(3) / 4095.0 * 2;
		Inner.Target = RP_GetValue(4) / 4095.0 * 300 - 150.0;

		OLED_Printf(0, 16, OLED_8X16, "Kp:%4.2f", Inner.Kp);
		OLED_Printf(0, 32, OLED_8X16, "Ki:%4.2f", Inner.Ki);
		OLED_Printf(0, 48, OLED_8X16, "Kd:%4.2f", Inner.Kd);

		OLED_Printf(64, 16, OLED_8X16, "Tar:%+04.0f", Inner.Target);
		OLED_Printf(64, 32, OLED_8X16, "Act:%+04.0f", Inner.Actual);
		OLED_Printf(64, 48, OLED_8X16, "Out:%+04.0f", Inner.Out);

		OLED_Update();

		Serial_Printf("%f,%f,%f\r\n", Inner.Target, Inner.Actual, Inner.Out);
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

			/*获取实际值*/
			Inner.Actual = Encoder_Get();

			PID_Update(&Inner); // pid处理

			/*设置输出值给被控对象*/
			Motor_SetPWM(Inner.Out);
		}

		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
}
