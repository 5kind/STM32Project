#include "infrared_count.h"
void InfraredSensor_Init(void){
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* GPIO Ports Clock Enable */
    RCC_GPIO_CLK_ENABLE(INFRARED_SENSOR_PORT);

    /*Configure GPIO pin Output Level */
    GPIO_InitStruct.Pin = INFRARED_SENSOR_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = INFRARED_SENSOR_SPEED;

    HAL_GPIO_Init(INFRARED_SENSOR_PORT, &GPIO_InitStruct);
}
