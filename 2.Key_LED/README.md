## GPIO 通用输入输出口
按键推荐使用IPU模式而不是INPUT，省去一个上拉电阻。

## 按键软件消抖

```mermaid
flowchart TD
    A(释放状态（IDLE）) -->|检测按下| B(按下消抖)
    B --> C{检测时间}
    C --> |大于T抖| D(按下状态（PressNum++）)
    C --> |小于T抖| E{PressNum>=1}
    D --> F{检测时间}
    E --> |Y| K
    E --> |N| A
    F --> |>T长| G(<长按>状态（PressNum=0）)
    F --> |检测释放| H(释放消抖)
    G --> |检测释放| H(释放消抖)
    H --> |消抖结束| I{按压次数}
    H --> |判断抖动 && PressNum=0| G
    H --> |判断抖动| D
    I --> |>=2| J[<双击>]
    I --> |=1| K(等待双击（RELEASED）)
    I --> |=0| A
    J -->  A
    K --> L{检测时间}
    L --> |>T双| M[<单击>]
    L --> |检测按下| B
    M --> A

```

## 硬件电路
![alt text](../Pictures/43ef29858a20a87cf8bd6dbd61d1a5b6.jpg)

## 说明
按下按键1，LED1反转
双击按键1，LED2反转
长按按键1，LED1、2反转
按键2类似