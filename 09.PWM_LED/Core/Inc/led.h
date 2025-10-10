#ifndef __LED_H
#define __LED_H

#include "main.h"

#define LED_

typedef struct {
    GPIO_TypeDef *Port;
    uint16_t Pin;
    uint32_t initPinState;
} LED_t;

void LED_Init(void);

#endif /* __LED_H */
