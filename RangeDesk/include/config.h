#pragma once

// RangeDesk —— HC-SR04 超声波测距 + SSD1306 OLED 距离面板
// 全局引脚、量程、阈值、时序与设备标识集中配置于此。

#define DEVICE_ID "rangedesk-01"

// ---- I2C OLED (SSD1306, 128x64) ----
#define PIN_SDA            21
#define PIN_SCL            22
#define OLED_ADDR          0x3C

// ---- HC-SR04 超声波模块 ----
#define PIN_TRIG           13
#define PIN_ECHO           12

// ---- 人机交互 ----
#define PIN_BUTTON        27   // 内部上拉，按下接 GND
#define PIN_LED            2   // 状态指示 LED

// ---- 测距量程与故障判定 ----
#define ULTRASONIC_TIMEOUT_US 30000UL  // echo 等待超时（µs），约对应 5 m 回波
#define MIN_VALID_CM       2.0f         // 小于该值视为无效回波（近距盲区）
#define MAX_VALID_CM       400.0f       // 大于该值视为超量程

// ---- 算法参数 ----
#define MEDIAN_WINDOW      5            // 中值滤波样本数
#define EMA_ALPHA          0.35f        // 指数滑动平均系数（0~1）
#define NEAR_THRESHOLD_CM  15.0f         // 接近报警距离阈值（cm）

// ---- 主循环时序（毫秒） ----
#define SAMPLE_PERIOD_MS   120           // 测距采样周期
#define UI_PERIOD_MS       200           // OLED 刷新周期
#define SERIAL_PERIOD_MS   200           // 串口 JSON 输出周期

// ---- 按键 ----
#define DEBOUNCE_MS        25
#define LONG_PRESS_MS      800

// ---- LED 指示 ----
#define LED_ALARM_HZ       4             // 接近报警快闪频率
#define LED_FAULT_HZ       1             // 传感器故障慢闪频率
