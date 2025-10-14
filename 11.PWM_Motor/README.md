## 硬件电路
```
STM32F103C8T6       TB6612FNG
+-----------+   +-------+-------+   LeftMotor
|    ...    |   |  ...     ...  |   +--------+
|    PA2    |-->|  PWMA    AO1  |-->| +      |
|    PA3    |-->|  PWMB    AO2  |-->| -      |
|    PA4    |-->|  AIN1         |   +--------+
|    PA5    |-->|  AIN2    BO1  |-->|  +     |
|    PA6    |-->|  BIN2    BO2  |-->|  -     |
|    PA7    |-->|  BIN1    ...  |   +--------+
|    PB0    |   +--------+------+   RightMotor
|    PB1    |-->|MotorKey|
|    ...    |   +--------+
+-----------+
```

## 软件定义
```
  ...
  LeftMotor.PWM = GPIO_PIN_2;
  LeftMotor.IN1 = GPIO_PIN_4;
  LeftMotor.IN2 = GPIO_PIN_5;
  ...
  RightMotor.PWM = GPIO_PIN_3;
  RightMotor.IN1 = GPIO_PIN_7;
  RightMotor.IN2 = GPIO_PIN_6;
  ...
```

## 说明
短按：速度+20
双击：速度-20
长按: 速度归零
显示左右电机速度
