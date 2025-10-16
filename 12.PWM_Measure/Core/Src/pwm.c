#include "pwm.h"

void PWM_Init(PWM_t * pwm){
    pwm->timHandle->Instance = pwm->timInstance;
    pwm->timHandle->Init.Prescaler = pwm->PrescalerDivider - 1;
    pwm->timHandle->Init.Period = pwm->AutoReloadValue - 1;
    pwm->timHandle->Init.ClockDivision = pwm->ClockDivision;
    pwm->timHandle->Init.CounterMode = pwm->CounterMode;
    pwm->timHandle->Init.RepetitionCounter = pwm->RepetitionCounter;
    if (HAL_TIM_PWM_Init(pwm->timHandle) != HAL_OK){
        Error_Handler();
    }
    TIM_OC_InitTypeDef sConfigOC = {0};
    sConfigOC.OCMode = pwm->OCMode;
    sConfigOC.Pulse = pwm->Pulse;
    sConfigOC.OCPolarity = pwm->OCPolarity;
    sConfigOC.OCFastMode = pwm->OCFastMode;
    for (int8_t i=0; i < pwm->NumChannels; i++){
        uint32_t current_channel = pwm->Channels[i];
        if (HAL_TIM_PWM_ConfigChannel(pwm->timHandle, &sConfigOC, current_channel) != HAL_OK){
            Error_Handler();
        }
        if (HAL_TIM_PWM_Start(pwm->timHandle, current_channel) != HAL_OK){
            Error_Handler();
        }
    }
}

