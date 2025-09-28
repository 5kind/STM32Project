#include "stm32f1xx_hal.h"

/**
  * @brief  Initialize GPIO Pin as Output
  * @param  Port: GPIO Port
  * @param  Pin: GPIO Pin
  * @retval None
  * @note   Applies to standard output devices like LEDs, buzzers, etc.
  */
void Sample_Output_Init(GPIO_TypeDef *Port, uint16_t Pin)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /*Configure GPIO pin Output Level */
    HAL_GPIO_WritePin(Port, Pin, GPIO_PIN_SET); // 默认高电平
    // HAL_GPIO_WritePin(Port, Pin, GPIO_PIN_RESET); // 默认低电平

    /*Configure GPIO pin */
    GPIO_InitStruct.Pin = Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(Port, &GPIO_InitStruct);
}
