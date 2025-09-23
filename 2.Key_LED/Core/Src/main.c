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
#include "main.h"
#include "pin.h"
#include "key.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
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
  // uint8_t KeyNum = 0;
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
  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  Sample_Output_Init(GPIOA, GPIO_PIN_1 | GPIO_PIN_2 );
  __HAL_RCC_GPIOB_CLK_ENABLE();
  Key_t Key1, Key2;
  Key_Init(&Key1, GPIOB, GPIO_PIN_1);
  Key_Init(&Key2, GPIOB, GPIO_PIN_11);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    Key_Process(&Key1);
    Key_Process(&Key2);
    if (Key1.Event != KEY_EVENT_NONE) {
        if (Key1.Event == KEY_EVENT_SHORT_PRESS) {
            Key1.Event = KEY_EVENT_NONE; // Clear event after processing
            HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_1);
        } else if (Key1.Event == KEY_EVENT_DOUBLE_PRESS) {
            Key1.Event = KEY_EVENT_NONE; // Clear event after processing
            HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_2);
        } else if (Key1.Event == KEY_EVENT_LONG_PRESS) {
            Key1.Event = KEY_EVENT_NONE; // Clear event after processing
            HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_1 | GPIO_PIN_2);
        }
    }
    if (Key2.Event != KEY_EVENT_NONE) {
        if (Key2.Event == KEY_EVENT_SHORT_PRESS) {
            Key2.Event = KEY_EVENT_NONE; // Clear event after processing
            HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_2);
        } else if (Key2.Event == KEY_EVENT_DOUBLE_PRESS) {
            Key2.Event = KEY_EVENT_NONE; // Clear event after processing
            HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_1);
        } else if (Key2.Event == KEY_EVENT_LONG_PRESS) {
            Key2.Event = KEY_EVENT_NONE; // Clear event after processing
            HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_1 | GPIO_PIN_2);
        }
    }
  }
  /* USER CODE END 3 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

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
