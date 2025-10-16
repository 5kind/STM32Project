#include "servo.h"
void Servo_Init(Servo_t *servo){
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = servo->Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(servo->Port, &GPIO_InitStruct);
}

void Servo_SetAngle(Servo_t *servo, float angle){
    servo->Angle = angle;
    __HAL_TIM_SetCompare(servo->timHandle, servo->Channel, (uint32_t)(angle * 2000 / 180.0 + 500));
}
