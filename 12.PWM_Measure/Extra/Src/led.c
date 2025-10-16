#include "led.h"

void LED_Init(LED_t *LED, GPIO_TypeDef *Port, uint16_t Pin, uint32_t initPinState)
{
    LED->Port = Port;
    LED->Pin = Pin;
    LED->initPinState = initPinState;

    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = LED->Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED->Port, &GPIO_InitStruct);
    HAL_GPIO_WritePin(LED->Port, LED->Pin, LED->initPinState);
}

// PWM
void BreathLED_Init(LED_t *LED, GPIO_TypeDef *Port, uint16_t Pin, uint32_t initPinState)
{
    LED->Port = Port;
    LED->Pin = Pin;
    LED->initPinState = initPinState;

    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = LED->Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED->Port, &GPIO_InitStruct);
}