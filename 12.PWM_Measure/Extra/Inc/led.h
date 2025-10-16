#ifndef __LED_H__
#define __LED_H__

#include "main.h"

typedef struct {
    GPIO_TypeDef *Port;
    uint16_t Pin;
    uint32_t initPinState;
} LED_t;

void LED_Init(LED_t *LED, GPIO_TypeDef *Port, uint16_t Pin, uint32_t initPinState);
void BreathLED_Init(LED_t *LED, GPIO_TypeDef *Port, uint16_t Pin, uint32_t initPinState);

#endif /* __LED_H__ */
