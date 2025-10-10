#include "rotary_count.h"
#include "stm32f1xx_hal_gpio.h"
#include "stm32f1xx_hal_rcc.h"
#include <stdint.h>

int16_t RotarySensor_Count = 0;

void RotaryCount_Init(void)
{
    RCC_GPIO_CLK_ENABLE(ROTARY_COUNT_PORT);
    // __HAL_RCC_AFIO_CLK_ENABLE();
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    /*Configure GPIO pin : PtPin */
    GPIO_InitStruct.Pin = ROTARY_COUNT_PIN_A | ROTARY_COUNT_PIN_B;
    GPIO_InitStruct.Mode = ROTARY_COUNT_MODE;
    GPIO_InitStruct.Pull = ROTARY_COUNT_PULL;
    GPIO_InitStruct.Speed = ROTARY_COUNT_SPEED;
    HAL_GPIO_Init(ROTARY_COUNT_PORT, &GPIO_InitStruct);

    /* EXTI interrupt init*/
    IRQn_Type exti_irqn_a = get_exti_irqn(ROTARY_COUNT_PIN_A);
    HAL_NVIC_SetPriority(exti_irqn_a, ROTARY_COUNT_PREPRIORITY_A, ROTARY_COUNT_SUBPRIORITY_A);
    HAL_NVIC_EnableIRQ(exti_irqn_a);

    IRQn_Type exti_irqn_b = get_exti_irqn(ROTARY_COUNT_PIN_B);
    HAL_NVIC_SetPriority(exti_irqn_b, ROTARY_COUNT_PREPRIORITY_B, ROTARY_COUNT_SUBPRIORITY_B);
    HAL_NVIC_EnableIRQ(exti_irqn_b);
}

int16_t RotaryCount_Get(void)
{
    int16_t Temp = RotarySensor_Count;
    RotarySensor_Count = 0;
    return Temp;
}

void EXTI0_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(ROTARY_COUNT_PIN_A);
}

void EXTI1_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(ROTARY_COUNT_PIN_B);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    // HAL_Delay(1); // 简单的防抖，硬实时可用定时器替代

    if (GPIO_Pin == ROTARY_COUNT_PIN_A) {
        if (HAL_GPIO_ReadPin(ROTARY_COUNT_PORT, ROTARY_COUNT_PIN_B) == GPIO_PIN_RESET) {
            RotarySensor_Count--;
        }
    } else if (GPIO_Pin == ROTARY_COUNT_PIN_B) {
        if (HAL_GPIO_ReadPin(ROTARY_COUNT_PORT, ROTARY_COUNT_PIN_A) == GPIO_PIN_RESET) {
            RotarySensor_Count++;
        }
    }
}
