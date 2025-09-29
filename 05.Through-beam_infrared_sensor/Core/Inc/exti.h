#ifndef __EXTI_H
#define __EXTI_H

#include "pin.h"
#include "stm32f103xb.h"

#define EXTI_Port GPIOB
#define EXTI_Pin GPIO_PIN_14
#define EXTI_Mode GPIO_MODE_IT_RISING_FALLING
#define EXTI_Pull GPIO_NOPULL
#define EXTI_Speed GPIO_SPEED_FREQ_HIGH

void EXTI_SetupInterruptPin();

#endif /* __EXTI_H */