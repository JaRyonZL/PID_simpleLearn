/*
 * @Author: JaRyon
 * @Date: 2026-08-08 15:49:22
 * @Email: jaryonzl@163.com
 */
#include "PID.h"


/**
 * @description: PID初始化 清空误差数据和输出值
 * @param {PID_t} *pid
 * @return {*}
 */
void PID_Init(PID_t *pid)
{
    pid->Error0 = 0;
    pid->Error1 = 0;
    pid->ErrorInt = 0;
    pid->Out = 0;
}


/**
 * @description: 标准PID计算更新
 * @param {PID_t} *pid  传入的PID参数
 * @return {*}
 */
void PID_Update(PID_t *pid)
{
    /*获取本次误差与上次误差*/
    pid->Error1 = pid->Error0;
    pid->Error0 = pid->Target - pid->Actual;
    /* 获取误差积分 */
    if(pid->Ki != 0)
    {
        pid->ErrorInt += pid->Error0;
    }
    else
    {
        pid->ErrorInt = 0;
    }
    /*PID计算*/
    pid->Out = pid->Kp * pid->Error0 
            + pid->Ki * pid->ErrorInt 
            + pid->Kd * (pid->Error0 - pid->Error1);
    /*输出限幅*/
    if(pid->Out >= pid->OutMax)
    {
        pid->Out = pid->OutMax;
    }
    if(pid->Out <= pid->OutMin)
    {
        pid->Out = pid->OutMin;
    }
}

