#include "count_sensor.h"
#include <sys/types.h>

uint16_t CountSensor_Count = 0;

/**
 * @brief EXTI15_10_IRQn handler
*/
void EXTI15_10_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(COUNT_SENSOR_PIN);
}

/**
 * @brief EXTI line detection callback
 * @param GPIO_Pin Specifies the pins connected EXTI line
 * @retval None
*/
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == COUNT_SENSOR_PIN) {
        // Handle the interrupt for the count sensor pin
        CountSensor_Count++;
    }
}
