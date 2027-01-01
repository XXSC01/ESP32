#pragma once

// ParcelScale —— HX711 应变片称重 + SSD1306 OLED 桌面包裹秤
// 全局引脚、量程、滤波、校准与时序参数集中在此。
// 所有参数均为编译期常量，便于按实际接线与传感器批次调整。

#define DEVICE_ID "parcelscale-01"

// ---- I2C OLED（SSD1306, 128x64）----
#define PIN_SDA            21
#define PIN_SCL            22
#define OLED_ADDR          0x3C

// ---- HX711 称重模块 ----
// DT（数据输出）接 GPIO25，SCK（时钟）接 GPIO26。
#define PIN_HX_DT          25
#define PIN_HX_SCK         26
#define HX_GAIN_CHANNEL_A  128   // 通道 A、增益 128（上电默认）
#define HX_READ_TIMEOUT_US 100000UL  // 等待 DT 拉低的超时（约 100 ms）

// ---- 人机交互 ----
#define PIN_BUTTON         27    // 内部上拉，按下接 GND；短按去皮，长按切换 g/kg
#define PIN_LED            2     // 状态 LED：稳定常亮、未校准/故障闪烁

// ---- 称重物理参数 ----
#define OVERLOAD_G         5000.0f  // 过载告警阈值（5 kg），按实际称重传感器修改
#define MIN_CAL_SPAN_COUNTS 200L    // 校准时有效载荷至少带来的原始码变化，防止空秤误标定
#define G_PER_KG           1000.0f

// ---- 滤波与稳定判定 ----
#define SAMPLE_PERIOD_MS   100     // 称重采样周期
#define FILTER_WINDOW      12      // 稳定判定滑动窗口（样本数）
#define STABLE_SPREAD_G    3.0f    // 窗口内最大-最小重量小于该值视为稳定（g）
#define STABLE_HOLD_MS     500     // 连续满足稳定条件的最短时长
#define EMA_ALPHA          0.30f   // 显示用指数滑动平均系数（0~1，越大越跟随）

// ---- 按键 ----
#define BUTTON_DEBOUNCE_MS 30
#define LONG_PRESS_MS      1000

// ---- 串口 ----
#define SERIAL_BAUD        115200
#define SERIAL_PERIOD_MS   200     // JSON 遥测输出周期

// ---- 单位 ----
#define UNIT_GRAM          0
#define UNIT_KILOGRAM      1
