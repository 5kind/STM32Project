#ifndef __SERVO_H__
#define __SERVO_H__

#include "main.h"

typedef struct {
    GPIO_TypeDef *Port;
    uint16_t Pin;
    float Angle;
    TIM_HandleTypeDef *timHandle;
    uint32_t Channel;
} Servo_t;

void Servo_Init(Servo_t *servo);
void Servo_SetAngle(Servo_t *servo, float angle);

#endif /* __SERVO_H__ */