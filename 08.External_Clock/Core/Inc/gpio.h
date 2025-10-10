#ifndef __GPIO_H
#define __GPIO_H

#include "main.h"

void RCC_GPIO_CLK_ENABLE(GPIO_TypeDef *Port);
void Sample_Output_Init(GPIO_TypeDef *Port, uint16_t Pin);
void Sample_Input_Init(GPIO_TypeDef *Port, uint16_t Pin);
void I2C_GPIO_Init(I2C_HandleTypeDef *hi2c, GPIO_TypeDef *Port, uint16_t SDA, uint16_t SCL);

#endif
