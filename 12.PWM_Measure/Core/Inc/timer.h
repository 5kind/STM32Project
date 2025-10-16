#ifndef __TIMER_H
#define __TIMER_H

#include "main.h"

extern uint16_t timer2_counter;
extern uint16_t InfraredSensor_Count;
extern TIM_HandleTypeDef htim2;


void Timer2_Init(void);
void External_Clock_Init(void);

#endif /* __TIMER_H */