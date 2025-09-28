#include "pin.h"
#include "stm32f1xx_hal_i2c.h"
// #include "stm32f1xx_hal.h"

/**
  * @brief  Enable GPIO Clock
  * @param  Port: GPIO Port
  * @retval None
  */
void RCC_GPIO_CLK_ENABLE(GPIO_TypeDef *Port)
{
    if (Port == GPIOA)
    {
        __HAL_RCC_GPIOA_CLK_ENABLE();
    }
    else if (Port == GPIOB)
    {
        __HAL_RCC_GPIOB_CLK_ENABLE();
    }
    else if (Port == GPIOC)
    {
        __HAL_RCC_GPIOC_CLK_ENABLE();
    }
    else if (Port == GPIOD)
    {
        __HAL_RCC_GPIOD_CLK_ENABLE();
    }
    else Error_Handler();
}

/**
  * @brief  Initialize GPIO Pin as Output
  * @param  Port: GPIO Port
  * @param  Pin: GPIO Pin
  * @retval None
  * @note   Applies to standard output devices like LEDs, buzzers, etc.
  */
void Sample_Output_Init(GPIO_TypeDef *Port, uint16_t Pin)
{
    RCC_GPIO_CLK_ENABLE(Port);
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

/**
  * @brief  Initialize GPIO Pin as Input
  * @param  Port: GPIO Port
  * @param  Pin: GPIO Pin
  * @retval None
  * @note   Applies to standard input devices like buttons, sensors, etc.
            Pull-up resistor enabled by default.
*/
void Sample_Input_Init(GPIO_TypeDef *Port, uint16_t Pin)
{
    RCC_GPIO_CLK_ENABLE(Port);
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /*Configure GPIO pin : PtPin */
    GPIO_InitStruct.Pin = Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(Port, &GPIO_InitStruct);
}

/**
  * @brief  Initialize GPIO Pin as I2C
  * @param  Port: GPIO Port
  * @param  SDA: GPIO Pin for SDA
  * @param  SCL: GPIO Pin for SCL
  * @retval None
*/
void I2C_GPIO_Init(I2C_HandleTypeDef *hi2c, GPIO_TypeDef *Port, uint16_t SDA, uint16_t SCL)
{
    RCC_GPIO_CLK_ENABLE(Port);
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /*Configure I2C SDA | SCL pin */
    GPIO_InitStruct.Pin = SDA | SCL;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(Port, &GPIO_InitStruct);

    /* Configure I2C alternate function */
    __HAL_AFIO_REMAP_I2C1_ENABLE();
    __HAL_RCC_I2C1_CLK_ENABLE();

    /* Configure I2C peripheral */
    hi2c->Instance = I2C1;
    hi2c->Init.ClockSpeed = 400000; // 400 kHz
    hi2c->Init.DutyCycle = I2C_DUTYCYCLE_2;
    hi2c->Init.OwnAddress1 = 0;
    hi2c->Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c->Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    hi2c->Init.OwnAddress2 = 0;
    hi2c->Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    hi2c->Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
    HAL_I2C_Init(hi2c);
}