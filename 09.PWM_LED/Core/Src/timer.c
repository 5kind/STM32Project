#include "timer.h"

void Timer2_Init(void)
{
    // Initialize timer peripherals here
    __HAL_RCC_TIM2_CLK_ENABLE();
    
    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 1 - 1;
    htim2.Init.Period = 10 - 1;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.RepetitionCounter = 0;

    External_Clock_Init();

    HAL_TIM_Base_Init(&htim2);
    __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);

    // Initialize timer interrupt/NVIC
    HAL_NVIC_SetPriority(TIM2_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);

    // Start the timer
    HAL_TIM_Base_Start_IT(&htim2);
}

void External_Clock_Init(void){
    TIM_ClockConfigTypeDef sClockSourceConfig = {0};
    sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_ETRMODE2;
    sClockSourceConfig.ClockPolarity = TIM_CLOCKPOLARITY_NONINVERTED;
    sClockSourceConfig.ClockPrescaler = TIM_CLOCKPRESCALER_DIV1;
    sClockSourceConfig.ClockFilter = 0x0;
    if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
    {
        Error_Handler();
    }
}

void TIM2_IRQHandler(void){
    // Call the HAL_TIM_IRQHandler function
    HAL_TIM_IRQHandler(&htim2);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
    // Check if the interrupt source is from TIM2
    if(htim->Instance == TIM2){
        // Toggle the LED
        // InfraredSensor_Count++;
    }
}
