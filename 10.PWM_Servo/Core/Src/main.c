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
// #include <main.h>
/* USER CODE END Includes */
/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */
/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
// #define MAX_DUTY_CYCLE 255
/* USER CODE END PD */
/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */
/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
I2C_HandleTypeDef hi2c1;
TIM_HandleTypeDef htim2;
/* USER CODE END PV */
/* USER CODE END PV */
/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
/* USER CODE END PFP */
/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void Angle_Process(float angle){

}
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
  PWM_INIT();
  Key_t ServoKey;
  float angle = 0;
  bool angle_changed = false;
  Key_Init(&ServoKey, GPIOB, GPIO_PIN_1);
  ssd1306_SetCursor(0, 0);
  ssd1306_printf("Angle: %f", angle);
  ssd1306_UpdateScreen();
  /* USER CODE END 2 */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    Key_Process(&ServoKey);
    switch (ServoKey.Event) {
      case KEY_EVENT_SHORT_PRESS:
        angle += 30;
        angle_changed = true;
        ServoKey.Event = KEY_EVENT_NONE;
        break;
      case KEY_EVENT_LONG_PRESS:
        angle =0;
        angle_changed = true;
        ServoKey.Event = KEY_EVENT_NONE;
        break;
      case KEY_EVENT_DOUBLE_PRESS:
        angle -= 30;
        angle_changed = true;
        ServoKey.Event = KEY_EVENT_NONE;
        break;
      default:
        break;
    }
    if (angle > 180) {
      angle = 0;
    }
    else if (angle < 0) {
      angle = 180;
    }
    if (angle_changed) {
      Servo_SetAngle(angle);
      angle_changed = false;
      ssd1306_SetCursor(0, 0);
      ssd1306_printf("Angle: %f   ", angle);
      ssd1306_UpdateScreen();
    }
  }
  /* USER CODE END 3 */
}

/* USER CODE BEGIN 4 */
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
