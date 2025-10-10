#include "led.h"
#include "gpio.h"
#include "stm32f1xx_hal_gpio.h"
#include <stdint.h>

void led_init(LED_t *LED, GPIO_TypeDef *Port, uint16_t Pin, uint32_t initPinState)
{
    LED->Port = Port;
    LED->Pin = Pin;
    LED->initPinState = initPinState;

    RCC_GPIO_CLK_ENABLE(LED->Port);
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = LED->Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED->Port, &GPIO_InitStruct);
    HAL_GPIO_WritePin(LED->Port, LED->Pin, LED->initPinState);
}
