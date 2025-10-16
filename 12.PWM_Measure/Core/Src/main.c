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
#include "ic.h"
#include "key.h"
#include <stdbool.h>
#include "motor.h"
#include "led.h"
#include "servo.h"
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
TIM_HandleTypeDef htim3;
LED_t BreathLED;
Servo_t Servo = {
  .Port = GPIOA,
  .Pin   = GPIO_PIN_1,
  .Angle = 0,
  .timHandle = &htim2,
  .Channel = TIM_CHANNEL_2
};
Key_t ServoKey;
const uint32_t PWM2_Channels[] = {
  TIM_CHANNEL_1,
  TIM_CHANNEL_2,
};
#define PWM2_NumChannels (sizeof(PWM2_Channels)/sizeof(PWM2_Channels[0]))
PWM_t PWM2 = {
  .timHandle = &htim2,
  .timInstance = TIM2,
  .PrescalerDivider = SERVO_PrescalerDivider,
  .AutoReloadValue = SERVO_AutoReloadValue,
  .ClockDivision = TIM_CLOCKDIVISION_DIV1,
  .CounterMode = TIM_COUNTERMODE_UP,
  .RepetitionCounter = 0,
  .Channels = PWM2_Channels,
  .NumChannels = PWM2_NumChannels,
  .OCMode = TIM_OCMODE_PWM1,
  .OCFastMode = TIM_OCFAST_DISABLE,
  .OCPolarity = TIM_OCPOLARITY_HIGH,
};
IC_t IC3 = {
  .timHandle = &htim3,
  .timInstance = TIM3,
  .Channels = {TIM_CHANNEL_1, TIM_CHANNEL_2},
};
const uint32_t gamma_lut[256] = {0, 0, 0, 1, 2, 4, 5, 7, 10, 13, 16, 20, 24, 29, 34, 39, 45, 52, 59, 66, 74, 82, 91, 101, 110, 121, 132, 143, 155, 167, 180, 194, 208, 223, 238, 253, 269, 286, 304, 321, 340, 359, 378, 398, 419, 440, 462, 484, 507, 531, 555, 580, 605, 631, 658, 685, 712, 741, 769, 799, 829, 860, 891, 923, 956, 989, 1022, 1057, 1092, 1127, 1164, 1201, 1238, 1276, 1315, 1354, 1395, 1435, 1477, 1519, 1561, 1604, 1648, 1693, 1738, 1784, 1830, 1878, 1925, 1974, 2023, 2073, 2123, 2174, 2226, 2278, 2332, 2385, 2440, 2495, 2551, 2607, 2664, 2722, 2780, 2840, 2899, 2960, 3021, 3083, 3146, 3209, 3273, 3337, 3403, 3469, 3535, 3603, 3671, 3740, 3809, 3879, 3950, 4022, 4094, 4167, 4241, 4315, 4390, 4466, 4543, 4620, 4698, 4777, 4856, 4936, 5017, 5098, 5181, 5263, 5347, 5432, 5517, 5602, 5689, 5776, 5864, 5953, 6043, 6133, 6224, 6315, 6408, 6501, 6595, 6689, 6784, 6881, 6977, 7075, 7173, 7272, 7372, 7472, 7574, 7675, 7778, 7882, 7986, 8091, 8197, 8303, 8410, 8518, 8627, 8736, 8846, 8957, 9069, 9182, 9295, 9409, 9524, 9639, 9755, 9872, 9990, 10109, 10228, 10348, 10469, 10590, 10713, 10836, 10960, 11085, 11210, 11336, 11463, 11591, 11719, 11849, 11979, 12110, 12241, 12374, 12507, 12641, 12776, 12911, 13047, 13184, 13322, 13461, 13600, 13741, 13882, 14023, 14166, 14309, 14453, 14598, 14744, 14891, 15038, 15186, 15335, 15485, 15635, 15786, 15938, 16091, 16245, 16399, 16555, 16711, 16867, 17025, 17183, 17343, 17503, 17664, 17825, 17988, 18151, 18315, 18480, 18646, 18812, 18979, 19147, 19316, 19486, 19657, 19828, 20000};
/* USER CODE END PV */
/* USER CODE END PV */
/* Private function prototypes -----------------------------------------------*/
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
  PWM_Init(&PWM2);
  IC_Init(&IC3);
  Key_Init(&ServoKey, GPIOB, GPIO_PIN_1);
  uint32_t light = 0;
  int8_t step=1;
  float angle = 0;
  bool angle_change = false;
  /* USER CODE END 2 */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    Key_Process(&ServoKey);
    light += step;
    if(light>=255 || light<=0) step = -step;
    __HAL_TIM_SetCompare(&htim2, TIM_CHANNEL_1, gamma_lut[light]);
    switch (ServoKey.Event) {
      case KEY_EVENT_SHORT_PRESS: {
        ServoKey.Event = KEY_EVENT_NONE;
        angle_change = true;
        angle += 30;
        break;
      }
      case KEY_EVENT_LONG_PRESS: {
        ServoKey.Event = KEY_EVENT_NONE;
        angle_change = true;
        angle = 0;
        break;
      }
      case KEY_EVENT_DOUBLE_PRESS: {
        ServoKey.Event = KEY_EVENT_NONE;
        angle_change = true;
        angle -= 30;
      }
      default: {
        break;
      }
    }
    if (angle>180) angle = 0;
    if(angle<0) angle = 180;
    if(angle_change) {
      Servo_SetAngle(&Servo, angle);
      angle_change = false;
    }
    ssd1306_SetCursor(0, 0);
    ssd1306_printf("Freq: %dHz     ", IC_GetFreq(&IC3, IC3.Channels[0]));
    ssd1306_SetCursor(0, 10);
    ssd1306_printf("Duty: %d%%     ", IC_GetDuty(&IC3));
    ssd1306_UpdateScreen();
    // HAL_Delay(10
    // HAL_Delay(10);
    /* USER CODE END WHILE */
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
