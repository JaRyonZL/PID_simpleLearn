/*
 * @Author: JaRyon
 * @Date: 2026-08-04 16:59:31
 * @Email: jaryonzl@163.com
 */
#ifndef __PWM_H
#define __PWM_H

#include "stm32f10x.h"

void PWM_Init(void);
void PWM_SetCompare1(uint16_t Compare);

#endif
