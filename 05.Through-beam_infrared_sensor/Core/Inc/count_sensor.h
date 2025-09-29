#ifndef __COUNT_SENSOR_H
#define __COUNT_SENSOR_H

#include "stm32f1xx_hal.h"


#define COUNT_SENSOR_PORT GPIOB
#define COUNT_SENSOR_PIN GPIO_PIN_14
extern uint16_t CountSensor_Count; //计数器

#endif /* __COUNT_SENSOR_H */