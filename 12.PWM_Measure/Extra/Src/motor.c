#include "motor.h"

void Motor_Init(Motor_t *Motor){
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = Motor->IN1 | Motor->IN2;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(Motor->Port,  &GPIO_InitStruct);
}

//由HAL_TIM_PWM_MspInit()函数中自动初始化
void Motor_PWM_Init(Motor_t *Motor){
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = Motor->PWM;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(Motor->Port,  &GPIO_InitStruct);
}

void Motor_SetSpeed(Motor_t *Motor, int8_t Speed){
    Motor->Speed = Speed;
    if(Speed>0){
        HAL_GPIO_WritePin(Motor->Port, Motor->IN1, GPIO_PIN_SET);
        HAL_GPIO_WritePin(Motor->Port, Motor->IN2, GPIO_PIN_RESET);
        __HAL_TIM_SetCompare(Motor->TIM, Motor->Channel, Speed);
    }else if(Speed<0){
        HAL_GPIO_WritePin(Motor->Port, Motor->IN1, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(Motor->Port, Motor->IN2, GPIO_PIN_SET);
        __HAL_TIM_SetCompare(Motor->TIM, Motor->Channel, -Speed);
    }else {
        HAL_GPIO_WritePin(Motor->Port, Motor->IN1, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(Motor->Port, Motor->IN2, GPIO_PIN_RESET);
        __HAL_TIM_SetCompare(Motor->TIM, Motor->Channel, 0);
    }
}
