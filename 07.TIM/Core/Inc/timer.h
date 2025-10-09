#ifndef __TIMER_H
#define __TIMER_H

#include "stm32f103xb.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_tim.h"

extern uint16_t timer2_counter;

extern TIM_HandleTypeDef htim2;

void Timer2_Init(void);

#endif /* __TIMER_H */