#ifndef __IC_H
#define __IC_H
#include "main.h"
#include <stdbool.h>

#define TIMER_CLOCK_FREQ 1000000UL // 1 MHz
#define STABILITY_THRESHOLD_PERCENT 10

#define IC_PrescalerDivider 72
#define IC_CounterMode TIM_COUNTERMODE_UP
#define IC_Period 0xFFFF
#define IC_ClockDivision TIM_CLOCKDIVISION_DIV1
#define IC_AutoReloadPreload TIM_AUTORELOAD_PRELOAD_DISABLE
#define IC1ICPolarity TIM_INPUTCHANNELPOLARITY_RISING
#define IC1ICSelection TIM_ICSELECTION_DIRECTTI
#define IC2ICPolarity TIM_INPUTCHANNELPOLARITY_FALLING
#define IC2ICSelection TIM_ICSELECTION_INDIRECTTI
#define IC_ICPrescaler TIM_ICPSC_DIV1
#define IC_ICFilter 0x0F

#define IC_InputTrigger TIM_TS_TI1FP1
#define IC_SlaveMode TIM_SLAVEMODE_RESET

typedef struct {
    TIM_HandleTypeDef *timHandle;
    TIM_TypeDef *timInstance;
    // Expect: 2 TIM_Channels
    uint32_t Channels[2];
} IC_t;

typedef struct {
    uint32_t freq;
    uint32_t duty;
    bool valid;
} IC_Result_t;

void IC_Init(IC_t *ic);
void HAL_TIM_IC_MspInit(TIM_HandleTypeDef *timHandle);
IC_Result_t IC_Measure(IC_t *ic);
uint32_t IC_GetFreq(IC_t *ic, uint32_t Channel);
uint32_t IC_GetDuty(IC_t *ic);

#endif /*__IC_H*/