#ifndef __CLOCK_CONF_H
#define __CLOCK_CONF_H

#include "main.h"
/**
  * @brief System Clock Configuration
  * @retval None
  */
#define SystemClock_Config SystemClock72MConfig

void SystemClock8MConfig(void);
void SystemClock72MConfig(void);

#endif /* __CLOCK_CONF_H */
