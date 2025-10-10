#ifndef __PWM_H
#define __PWM_H

#include "main.h"

extern TIM_HandleTypeDef htim2;

void BreathLED_Init(void);
void HAL_TIM_PWM_MspInit(TIM_HandleTypeDef* htim);

#endif
