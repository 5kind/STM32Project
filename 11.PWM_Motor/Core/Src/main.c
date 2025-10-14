/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ssd1306_ext.h"
#include "clock_conf.h"
#include "exti.h"
#include "gpio.h"
#include "pwm.h"
#include "key.h"
#include <stdbool.h>
#include "motor.h"
// #include <main.h>
/* USER CODE END Includes */
/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */
/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */
/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */
/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
I2C_HandleTypeDef hi2c1;
TIM_HandleTypeDef htim2;
Motor_t LeftMotor;
Motor_t RightMotor;
/* USER CODE END PV */
/* USER CODE END PV */
/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
void HAL_TIM_PWM_MspInit(TIM_HandleTypeDef *htim);
/* USER CODE END PFP */
/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END 0 */
/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{  
  /* USER CODE BEGIN 1 */
  /* USER CODE END 1 */
  /* MCU Configuration--------------------------------------------------------*/
  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();
  /* USER CODE BEGIN Init */
  /* USER CODE END Init */
  /* Configure the system clock */
  SystemClock_Config();
  /* USER CODE BEGIN SysInit */
  /* USER CODE END SysInit */
  /* Initialize all configured peripherals */
  /* USER CODE BEGIN 2 */
  I2C_GPIO_Init(&hi2c1, GPIOB, GPIO_PIN_9, GPIO_PIN_8);
  ssd1306_Init();
  ssd1306_Fill(Black);
  int8_t speed = 0;
  bool speed_changed = false;
  LeftMotor.Port = GPIOA,
  LeftMotor.PWM = GPIO_PIN_2;
  LeftMotor.IN1 = GPIO_PIN_4;
  LeftMotor.IN2 = GPIO_PIN_5;
  LeftMotor.TIM = &htim2;
  LeftMotor.Channel = TIM_CHANNEL_3;
  LeftMotor.Speed = speed;
  Motor_Init(&LeftMotor);
  RightMotor.Port = GPIOA,
  RightMotor.PWM = GPIO_PIN_3;
  RightMotor.IN1 = GPIO_PIN_7;
  RightMotor.IN2 = GPIO_PIN_6;
  RightMotor.TIM = &htim2;
  RightMotor.Channel = TIM_CHANNEL_4;
  RightMotor.Speed = -speed;
  Motor_Init(&RightMotor);
  PWM_INIT();
  Key_t MotorKey;
  Key_Init(&MotorKey, GPIOB, GPIO_PIN_1);
  ssd1306_SetCursor(0, 0);
  ssd1306_printf("LeftSpeed : %d",LeftMotor.Speed);
  ssd1306_SetCursor(0, 10);
  ssd1306_printf("RightSpeed: %d",RightMotor.Speed);
  ssd1306_UpdateScreen();
  /* USER CODE END 2 */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    Key_Process(&MotorKey);
    switch (MotorKey.Event) {
      case KEY_EVENT_SHORT_PRESS: {
        speed += 20;
        speed_changed = true;
        MotorKey.Event = KEY_EVENT_NONE;
        break;
      }
      case KEY_EVENT_DOUBLE_PRESS: {
        speed -= 20;
        speed_changed = true;
        MotorKey.Event = KEY_EVENT_NONE;
        break;
      }
      case KEY_EVENT_LONG_PRESS: {
        speed = 0;
        speed_changed = true;
        MotorKey.Event = KEY_EVENT_NONE;
        break;
      }
      default: {
        break;
      }
    }
    if (speed_changed) {
      if (speed > 100) {
        speed = -100;
      } else if (speed < -100) {
        speed = 100;
      }
      Motor_SetSpeed(&LeftMotor, speed);
      Motor_SetSpeed(&RightMotor, -speed);
      ssd1306_SetCursor(0, 0);
      ssd1306_printf("LeftSpeed : %d   ",LeftMotor.Speed);
      ssd1306_SetCursor(0, 10);
      ssd1306_printf("RightSpeed: %d   ",RightMotor.Speed);
      ssd1306_UpdateScreen();
    }
  }
  /* USER CODE END 3 */
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PWM_MspInit(TIM_HandleTypeDef *htim){
  if (htim->Instance == TIM2){
    Motor_PWM_Init(&LeftMotor);
    Motor_PWM_Init(&RightMotor);
  }
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
    HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
    HAL_Delay(500); // Wait for 500ms
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
/* USER CODE END 4 */
