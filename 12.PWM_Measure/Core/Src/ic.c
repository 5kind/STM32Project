#include "ic.h"

static uint32_t last_period_count = 0;
static uint32_t last_pulse_count = 0;

void IC_Init(IC_t *ic){
    // --- Timer Base Configuration ---
    ic->timHandle->Instance = ic->timInstance;
    ic->timHandle->Init.Prescaler = IC_PrescalerDivider - 1;
    ic->timHandle->Init.Period = IC_Period;
    ic->timHandle->Init.AutoReloadPreload = IC_AutoReloadPreload;
    ic->timHandle->Init.ClockDivision = IC_ClockDivision;
    ic->timHandle->Init.CounterMode = IC_CounterMode;
    if (HAL_TIM_IC_Init(ic->timHandle) != HAL_OK){
        Error_Handler();
    }
    // --- Input Capture Configuration ---
    TIM_IC_InitTypeDef sConfigIC = {0};
    sConfigIC.ICPolarity = IC1ICPolarity;
    sConfigIC.ICSelection = IC1ICSelection;
    sConfigIC.ICPrescaler = IC_ICPrescaler;
    sConfigIC.ICFilter = IC_ICFilter;
    if (HAL_TIM_IC_ConfigChannel(ic->timHandle, &sConfigIC, ic->Channels[0]) != HAL_OK){
        Error_Handler();
    }
    // Configure second channel
    sConfigIC.ICPolarity = IC2ICPolarity;
    sConfigIC.ICSelection = IC2ICSelection;
    if (HAL_TIM_IC_ConfigChannel(ic->timHandle, &sConfigIC, ic->Channels[1]) != HAL_OK){
        Error_Handler();
    }
    // --- Slave Configuration ---
    TIM_SlaveConfigTypeDef sSlaveConfig = {0};
    sSlaveConfig.InputTrigger = IC_InputTrigger;
    sSlaveConfig.SlaveMode = IC_SlaveMode;
    if (HAL_TIM_SlaveConfigSynchro(ic->timHandle, &sSlaveConfig) != HAL_OK){
        Error_Handler();
    }
    // Start PWMI Measurement
    if (HAL_TIM_IC_Start(ic->timHandle, ic->Channels[0]) != HAL_OK){
        Error_Handler();
    }
    if (HAL_TIM_IC_Start(ic->timHandle, ic->Channels[1]) != HAL_OK){
        Error_Handler();
    }
}

void HAL_TIM_IC_MspInit(TIM_HandleTypeDef *timHandle){
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    if (timHandle->Instance == TIM3){
        __HAL_RCC_TIM3_CLK_ENABLE();
        __HAL_RCC_GPIOA_CLK_ENABLE();
        GPIO_InitStruct.Pin = GPIO_PIN_6;
        #ifdef STM32F1
        // F1系列：输入捕获的复用功能配置
        // 模式：浮空输入 (Input Floating)
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT; 
        GPIO_InitStruct.Pull = GPIO_PULLUP; 
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        #else 
        // 较新系列 (F4/F7/H7)
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP; 
        GPIO_InitStruct.Pull = GPIO_PULLUP; // 信号通常来自外部源，无需内部拉电阻
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        GPIO_InitStruct.Alternate = GPIO_AF2_TIM3; // 查阅数据手册确定正确的 AF
        #endif
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    }
}

static bool IC_IsStable(uint32_t current_count, uint32_t *last_count){
    if (*last_count == 0){
        *last_count = current_count;
        return false;
    }
    uint32_t diff_percent;
    if (current_count > *last_count){
        diff_percent = (current_count - *last_count) * 100 / *last_count;
    } else {
        diff_percent = (*last_count - current_count) * 100 / *last_count;
    }
    if (diff_percent < STABILITY_THRESHOLD_PERCENT){
        *last_count = current_count;
        return true;
    } else {
        *last_count = current_count;
        return false;
    }
}

IC_Result_t IC_Measure(IC_t *ic){
    IC_Result_t result = {0,0,false};
    uint32_t period_count = HAL_TIM_ReadCapturedValue(ic->timHandle, ic->Channels[0]);
    uint32_t pulse_count = HAL_TIM_ReadCapturedValue(ic->timHandle, ic->Channels[1]);

    if (IC_IsStable(period_count, &last_period_count) && IC_IsStable(pulse_count, &last_pulse_count)){
        result.freq = TIMER_CLOCK_FREQ / period_count;
        result.duty = (pulse_count * 100) / period_count;
        result.valid = true;
    }
    return result;
}

uint32_t IC_GetFreq(IC_t *ic, uint32_t Channel){
    uint32_t period_count = HAL_TIM_ReadCapturedValue(ic->timHandle, Channel);
    if (period_count == 0){
        return 0;
    }
    return TIMER_CLOCK_FREQ / period_count;
}

uint32_t IC_GetDuty(IC_t *ic){
    uint32_t pulse_count = HAL_TIM_ReadCapturedValue(ic->timHandle, ic->Channels[1]);
    uint32_t period_count = HAL_TIM_ReadCapturedValue(ic->timHandle, ic->Channels[0]);
    if (period_count == 0){
        return 0;
    }
    return (pulse_count * 100) / period_count;
}
