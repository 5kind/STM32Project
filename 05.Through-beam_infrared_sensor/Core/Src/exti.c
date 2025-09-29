#include "exti.h"

/**
 * @brief  Returns the IRQn for the given pin
 * @param  Pin: GPIO pin
 * @retval IRQn
*/
static IRQn_Type get_exti_irqn(uint16_t Pin)
{
    switch (Pin) {
        case GPIO_PIN_0:
            return EXTI0_IRQn;
        case GPIO_PIN_1:
            return EXTI1_IRQn;
        case GPIO_PIN_2:
            return EXTI2_IRQn;
        case GPIO_PIN_3:
            return EXTI3_IRQn;
        case GPIO_PIN_4:
            return EXTI4_IRQn;
        case GPIO_PIN_5:
        case GPIO_PIN_6:
        case GPIO_PIN_7:
        case GPIO_PIN_8:
        case GPIO_PIN_9:
            return EXTI9_5_IRQn;
        case GPIO_PIN_10:
        case GPIO_PIN_11:
        case GPIO_PIN_12:
        case GPIO_PIN_13:
        case GPIO_PIN_14:
        case GPIO_PIN_15:
            return EXTI15_10_IRQn;
        default:
            Error_Handler();
    }
    return 0;
}

/**
 * @brief  Initializes the GPIO pin as an interrupt input
 * @param  Port: GPIO port
 * @param  Pin: GPIO pin
 * @retval None
*/
void EXTI_SetupInterruptPin(void)
{
    RCC_GPIO_CLK_ENABLE(EXTI_Port);
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /*Configure GPIO pin : PtPin */
    GPIO_InitStruct.Pin = EXTI_Pin;
    GPIO_InitStruct.Mode = EXTI_Mode;
    GPIO_InitStruct.Pull = EXTI_Pull;
    GPIO_InitStruct.Speed = EXTI_Speed;
    HAL_GPIO_Init(EXTI_Port, &GPIO_InitStruct);

    /* EXTI interrupt init*/
    IRQn_Type exti_irqn= get_exti_irqn(EXTI_Pin);
    HAL_NVIC_SetPriority(exti_irqn, 1, 1);
    HAL_NVIC_EnableIRQ(exti_irqn);
}