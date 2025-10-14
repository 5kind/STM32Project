#ifndef __PWM_H
#define __PWM_H

#include "main.h"

// PWM初始化参数：
// 1. 核心频率和周期参数 (用于计算 PWM 频率)，将在PWM_INIT中-1后初始化
#define PWM_PRESCALE 36
#define PWM_PERIOD 100
// 2. PWM占空比参数
#define PWM_INITIAL_PULSE 0
// 3. 定时器通道参数（用于切换设备）
#define PWM_TIM_HANDLE htim2
#define PWM_TIM_INSTANCE TIM2
static const uint32_t PWM_CHANNELS[] = {
    TIM_CHANNEL_3,
    TIM_CHANNEL_4
};
// #define PWM_CHANNEL TIM_CHANNEL_2
// 4. 其他定义
#define PWM_CLOCK_DIVISION TIM_CLOCKDIVISION_DIV1
#define PWM_COUNTER_MODE TIM_COUNTERMODE_UP
#define PWM_OC_POLARITY TIM_OCPOLARITY_HIGH
#define NUM_PWM_CHANNELS (sizeof(PWM_CHANNELS) / sizeof(PWM_CHANNELS[0]))

// // 呼吸灯初始化参数：
#define BreathLED_PORT GPIOA
#define BreathLED_PIN GPIO_PIN_0
#define BreathLED_CHANNEL PWM_CHANNELS[0]

// // 舵机初始化参数：
#define SERVO_PORT GPIOA
#define SERVO_PIN GPIO_PIN_1
#define SERVO_CHANNEL PWM_CHANNELS[0]


extern TIM_HandleTypeDef htim2;

void PWM_INIT(void);
void Servo_Init(void);
void BreathLED_Init(void);
void Servo_SetAngle(float angle);
// void HAL_TIM_PWM_MspInit(TIM_HandleTypeDef* timHandle);

#endif /* __PWM_H */
