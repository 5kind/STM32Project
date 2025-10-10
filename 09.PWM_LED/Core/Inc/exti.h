#ifndef __EXTI_H
#define __EXTI_H

#include "gpio.h"

IRQn_Type get_exti_irqn(uint16_t Pin);

#endif /* __EXTI_H */
