#ifndef __CLOCK_CONF_H__
#define __CLOCK_CONF_H__

#include "main.h"
/**
  * @brief System Clock Configuration
  * @retval None
  */
#define SystemClock_Config SystemClock72MConfig

void SystemClock8MConfig(void);
void SystemClock72MConfig(void);

#endif /* __CLOCK_CONF_H__ */
