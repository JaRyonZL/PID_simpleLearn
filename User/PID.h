#ifndef __PID_H
#define __PID_H

#include "stm32f10x.h"


// 定义PID成员结构体
typedef struct{
    float Target;
    float Actual;
	float Out;

	float Kp;
	float Ki;
	float Kd;

	float Error0;
	float Error1;
	float ErrorInt;

    float OutMax;
    float OutMin;
}PID_t;

void PID_Update(PID_t *pid);
void PID_Init(PID_t *pid);

#endif // __PID_H
