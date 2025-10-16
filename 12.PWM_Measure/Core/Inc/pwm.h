#ifndef __PWM_H
#define __PWM_H

#include "main.h"

// PWM实用参数:(STM32F103C8T6:MAX:72MHZ)
// LED呼吸灯频率 (1kHZ):以免屏闪
#define BreathLED_PrescalerDivider 720
#define BreathLED_AutoReloadValue 100    //(0-100)对应亮度
// 舵机频率 (50HZ): 平滑调整/0.5-2.5ms
#define SERVO_PrescalerDivider 72
#define SERVO_AutoReloadValue 20000
// 电机频率 (20kHZ): 以免啸叫
#define MOTOR_PrescalerDivider 36
#define MOTOR_AutoReloadValue 100
// PWMI参数：
#define TIMER_CLOCK_FREQ 1000000UL // 1MHz, 1us per tick

typedef struct {
    TIM_HandleTypeDef *timHandle;
    TIM_TypeDef *timInstance;
    uint32_t PrescalerDivider;
    uint32_t AutoReloadValue;
    uint32_t ClockDivision;
    uint32_t CounterMode;
    uint32_t RepetitionCounter;
    const uint32_t *Channels;
    uint8_t NumChannels;
    uint32_t OCMode;
    uint32_t Pulse;
    uint32_t OCPolarity;
    uint32_t OCFastMode;
} PWM_t;



void PWM_Init(PWM_t * pwm);

#endif /* __PWM_H */
