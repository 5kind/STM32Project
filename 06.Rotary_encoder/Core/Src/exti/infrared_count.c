#include "infrared_count.h"

uint16_t InfraredSensor_Count = 0;
/**
 * @brief  Initializes the infrared sensor
 * @retval None
 */
void InfraredSensor_Init(void)
{
    RCC_GPIO_CLK_ENABLE(INFRARED_SENSOR_PORT);
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /*Configure GPIO pin : PtPin */
    GPIO_InitStruct.Pin = INFRARED_SENSOR_PIN;
    GPIO_InitStruct.Mode = INFRARED_SENSOR_MODE;
    GPIO_InitStruct.Pull = INFRARED_SENSOR_PULL;
    GPIO_InitStruct.Speed = INFRARED_SENSOR_SPEED;
    HAL_GPIO_Init(INFRARED_SENSOR_PORT, &GPIO_InitStruct);

    /* EXTI interrupt init*/
    IRQn_Type exti_irqn= get_exti_irqn(INFRARED_SENSOR_PIN);
    HAL_NVIC_SetPriority(exti_irqn, INFRARED_SENSOR_PREPRIORITY, INFRARED_SENSOR_SUBPRIORITY);
    HAL_NVIC_EnableIRQ(exti_irqn);
}

/**
 * @brief EXTI15_10_IRQn handler, for infrared sensor
*/
void EXTI15_10_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(INFRARED_SENSOR_PIN);
}

/**
 * @brief EXTI line detection callback
 * @param GPIO_Pin Specifies the pins connected EXTI line
 * @retval None
*/
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == INFRARED_SENSOR_PIN) {
        // Handle the interrupt for the infrared sensor pin
        InfraredSensor_Count++;
    }
}
