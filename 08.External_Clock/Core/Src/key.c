#include "key.h"

#define DEBOUNCE_DELAY 20 // 20 ms debounce delay
#define DOUBLE_PRESS_TIME 300 // 300 ms double press time
#define LONG_PRESS_TIME 1000 // 1 s long press time

/**
  * @brief  Initialize Key
  * @param  key: Key structure
  * @param  Port: GPIO Port
  * @param  Pin: GPIO Pin; Only one pin can be initialized each time
  * @retval None
  * @note   Release: High electric level, Press: Low electric level,
  */
void Key_Init(Key_t *key, GPIO_TypeDef *Port, uint16_t Pin)
{
    RCC_GPIO_CLK_ENABLE(Port);
    uint32_t currentTime = HAL_GetTick();
    // Initialize GPIO for Key
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(Port, &GPIO_InitStruct);
    // Initialize Key structure: Key Information
    key->Port = Port;
    key->Pin = Pin;
    // Initialize Key structure: Key State
    key->State = KEY_STATE_IDLE;
    key->Event = KEY_EVENT_NONE;
    key->PressNum = 0;
    // 上次稳定时引脚状态：默认高电平（未按下）
    if (GPIO_InitStruct.Pull != GPIO_PULLUP) {
        key->initPinState = GPIO_PIN_RESET;
    } else {
        key->initPinState = GPIO_PIN_SET;
    }
    key->lastPinState = key->initPinState;
    key->lastActionTick = currentTime;
}

/**
  * @brief  Key state machine, call this function in the main loop
  * @param  key: Key structure
  * @retval None
  * @note   Event-driven design, non-blocking,
  *         Need clear event in the main loop after processing
  */
void Key_Process(Key_t *key) {
    uint8_t currentPinState = HAL_GPIO_ReadPin(key->Port, key->Pin);
    // 获取当前按键状态
    switch (key->State) {
        case KEY_STATE_IDLE:
            // 检测到状态变化，进入消抖状态
            if (currentPinState != key->lastPinState) {
                key->State = KEY_STATE_DEBOUNCE_PRESSED;
                key->lastActionTick = HAL_GetTick();
            }
            break;
        case KEY_STATE_DEBOUNCE_PRESSED:
            if ((HAL_GetTick() - key->lastActionTick) > DEBOUNCE_DELAY) {
                // 消抖时间到，检查状态是否稳定
                if (currentPinState != key->lastPinState) {
                    // 状态变化，更新状态
                    key->PressNum++;
                    key->State = KEY_STATE_PRESSED;
                    key->lastPinState = currentPinState;
                    key->lastActionTick = HAL_GetTick();
                } else {
                    // 确认为抖动：
                    if (key->PressNum >= 1) {
                        // 返回释放状态，等待下一次按下/超时
                        key->State = KEY_STATE_RELEASED;
                    }
                    else {
                        // 返回空闲状态，等待下一次按下
                        key->State = KEY_STATE_IDLE;
                    }
                }
            }
            break;
        case KEY_STATE_PRESSED:
            if (currentPinState != key->lastPinState) {
                // 检测到松开，进入释放消抖状态
                key->State = KEY_STATE_DEBOUNCE_RELEASED;
                key->lastActionTick = HAL_GetTick();
            } else if ((HAL_GetTick() - key->lastActionTick) > LONG_PRESS_TIME) {
                // 长按检测，进入长按状态
                key->PressNum = 0;
                key->State = KEY_STATE_LONG_PRESS;
                key->Event = KEY_EVENT_LONG_PRESS;
            }
            break;
        case KEY_STATE_LONG_PRESS:
            if (currentPinState != key->lastPinState) {
                // 长按状态检测到松开，进入释放消抖状态
                key->State = KEY_STATE_DEBOUNCE_RELEASED;
                key->lastActionTick = HAL_GetTick();
            }
            break;

        case KEY_STATE_DEBOUNCE_RELEASED:
            if ((HAL_GetTick() - key->lastActionTick) > DEBOUNCE_DELAY) {
                // 消抖时间到，检查状态是否稳定
                if (currentPinState != key->lastPinState) {
                    // 状态变化，更新状态/事件：
                    key->lastPinState = currentPinState;
                    if (key->PressNum == 0) {
                        // 长按松开，重置状态
                        key->State = KEY_STATE_IDLE;
                    } else if (key->PressNum >= 2) {
                        // 双击松开，进入空闲并触发双击事件
                        key->State = KEY_STATE_IDLE;
                        key->Event = KEY_EVENT_DOUBLE_PRESS;
                        key->PressNum = 0; // Reset press count after double press
                    } else {
                        // 短按松开，进入等待双击状态
                        key->State = KEY_STATE_RELEASED;
                        key->lastActionTick = HAL_GetTick();
                    }
                } else {
                    // 确认为抖动：
                    if (key->PressNum == 0) {
                        // 返回长按状态
                        key->State = KEY_STATE_LONG_PRESS;
                    }
                    else {
                        // 返回按下状态
                        key->State = KEY_STATE_PRESSED;
                    }
                }
            }
            break;
        case KEY_STATE_RELEASED:
            if ((HAL_GetTick() - key->lastActionTick) > DOUBLE_PRESS_TIME) {
                // 超过双击时间，触发短按事件
                key->State = KEY_STATE_IDLE;
                if (key->PressNum == 1) {
                    key->Event = KEY_EVENT_SHORT_PRESS;
                } else if (key->PressNum >= 2) {
                    key->Event = KEY_EVENT_DOUBLE_PRESS;
                }
                key->PressNum = 0; // Reset press count after short press
            } else if (currentPinState != key->lastPinState) {
                // 检测到再次按下，进入消抖按下状态
                key->State = KEY_STATE_DEBOUNCE_PRESSED;
                key->lastActionTick = HAL_GetTick();
            }
            break;
        default:
            key->State = KEY_STATE_IDLE;
            break;
    }
}
