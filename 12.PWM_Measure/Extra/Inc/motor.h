#ifndef __MOTOR_H__
#define __MOTOR_H__

#include "main.h"
// 电机初始化参数：
typedef struct {
    GPIO_TypeDef *Port;
    uint16_t PWM;
    uint16_t IN1;
    uint16_t IN2;
    TIM_HandleTypeDef *TIM;
    uint32_t Channel;
    int8_t Speed;
} Motor_t;

void Motor_Init(Motor_t *Motor);
void Motor_PWM_Init(Motor_t *Motor);
void Motor_SetSpeed(Motor_t *Motor, int8_t Speed);

#endif /* __MOTOR_H__ */