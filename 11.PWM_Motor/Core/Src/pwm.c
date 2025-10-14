#include "pwm.h"

void PWM_INIT(void){
    PWM_TIM_HANDLE.Instance = PWM_TIM_INSTANCE;
    PWM_TIM_HANDLE.Init.Prescaler = PWM_PRESCALE - 1;
    PWM_TIM_HANDLE.Init.Period = PWM_PERIOD - 1;
    PWM_TIM_HANDLE.Init.ClockDivision = PWM_CLOCK_DIVISION;
    PWM_TIM_HANDLE.Init.CounterMode = PWM_COUNTER_MODE;
    PWM_TIM_HANDLE.Init.RepetitionCounter = 0;

    if (HAL_TIM_PWM_Init(&PWM_TIM_HANDLE) != HAL_OK){
        Error_Handler();
    }

    TIM_OC_InitTypeDef sConfigOC = {0};
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = PWM_INITIAL_PULSE;
    sConfigOC.OCPolarity = PWM_OC_POLARITY;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    for (uint32_t i = 0; i < NUM_PWM_CHANNELS; i++){
        uint32_t current_channel = PWM_CHANNELS[i];
        if (HAL_TIM_PWM_ConfigChannel(&PWM_TIM_HANDLE, &sConfigOC, current_channel) != HAL_OK){
            Error_Handler();
        }
        if (HAL_TIM_PWM_Start(&PWM_TIM_HANDLE, current_channel) != HAL_OK){
            Error_Handler();
        }
    }
}

void BreathLED_Init(void){
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    /**PWM_TIM_INSTANCE GPIO Configuration    
    PA0-WKUP     ------> TIM2_CH1 
    */
    GPIO_InitStruct.Pin = BreathLED_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(BreathLED_PORT, &GPIO_InitStruct);
}
void Servo_Init(void){
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    /**PWM_TIM_INSTANCE GPIO Configuration    
    PA1     ------> TIM2_CH2 
    */
    GPIO_InitStruct.Pin = SERVO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(SERVO_PORT, &GPIO_InitStruct);
}

// void HAL_TIM_PWM_MspInit(TIM_HandleTypeDef* timHandle){
//     if (timHandle->Instance==PWM_TIM_INSTANCE){
//         BreathLED_Init();
//     }
// }

/**
* @brief Set the angle of the servo motor
* @param angle: The angle to set the servo motor to, in degrees
* @return None
* @note: The angle is converted to a pulse width using the formula: pulse_width = (angle * 2000 / 180) + 500
*/
void Servo_SetAngle(float angle){
    __HAL_TIM_SetCompare(&PWM_TIM_HANDLE, SERVO_CHANNEL, (uint32_t)(angle * 2000 / 180.0 + 500));
}
