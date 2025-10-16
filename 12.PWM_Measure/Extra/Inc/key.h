#ifndef __KEY_H__
#define __KEY_H__

#include "main.h"

#define DEBOUNCE_DELAY 20 // 20 ms debounce delay
#define DOUBLE_PRESS_TIME 200 // 200 ms double press time
#define LONG_PRESS_TIME 1000 // 1 s long press time

typedef enum {
    KEY_STATE_IDLE=0,           // 松开状态
    KEY_STATE_DEBOUNCE_PRESSED, // 消抖按下
    KEY_STATE_PRESSED,          // 按下状态
    KEY_STATE_LONG_PRESS,       // 长按状态
    KEY_STATE_DEBOUNCE_LONG,    // 长按消抖
    KEY_STATE_DEBOUNCE_RELEASED,// 消抖松开
    KEY_STATE_RELEASED          // 等待双击
} KeyState_t;

typedef enum {
    KEY_EVENT_NONE=0,        // 无事件
    KEY_EVENT_SHORT_PRESS,   // 短按事件
    KEY_EVENT_DOUBLE_PRESS,  // 双击事件
    KEY_EVENT_LONG_PRESS     // 长按事件
} KeyEvent_t;

typedef struct {
    // 指定按键连接的GPIO端口和引脚
    GPIO_TypeDef *Port;
    uint16_t Pin;
    uint32_t initPinState;      // 初始引脚状态
    // 按键状态机当前状态
    KeyState_t State;
    KeyEvent_t Event;
    uint8_t PressNum;           // 按压次数
    uint32_t lastPinState;      // 上次引脚状态
    uint32_t lastActionTick;    // 上次动作时间

} Key_t;

void Key_Init(Key_t *key, GPIO_TypeDef *Port, uint16_t Pin);
void Key_Process(Key_t *key);

#endif /* __KEY_H__ */
