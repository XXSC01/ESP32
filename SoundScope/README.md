# SoundScope

传感器 + 显示方向的 ESP32 小项目：基于驻极体麦克风模块的模拟输出做声级监测，
在自绘的 SSD1306 OLED 条形面板上显示当前声级、保持峰值与平均值，并通过串口输出
JSON 遥测供 Python 监控脚本落地为 CSV。整机纯离线运行，不连接 Wi-Fi，不使用 MQTT
或任何网络协议，外部数据通路仅为 USB 串口。

## 功能

- **声级采集**：固定窗口采样麦克风 ADC，去除直流偏置后计算 RMS 幅值，映射到
  0–100% 声级刻度；采样窗口无起伏时判定前端故障（断线 / 短路 / ADC 卡死）。
- **峰值保持**：峰值标记在保持窗口内停留，超时后缓慢回落；长按按键清零峰值。
- **平均平滑**：指数滑动平均（EMA）显示平均声级，抑制瞬时跳动。
- **本地面板**：128×64 SSD1306 OLED 两页自动轮换——
  - 第 1 页：标题、当前声级条形图、峰值标记、峰值百分比与报警 / 故障状态。
  - 第 2 页：峰值、平均值、累计采样窗口数、报警开关与故障状态。
- **状态指示**：超阈值时 LED 4 Hz 快闪报警；麦克风前端故障时 1 Hz 慢闪；正常
  熄灭。非阻塞闪烁，不阻塞主循环。
- **串口遥测**：每 200 ms 输出一行 JSON；Python 脚本解析后可记录为 CSV。

## 硬件接线（esp32dev）

| 功能 | 模块引脚 | ESP32 引脚 |
| --- | --- | --- |
| I2C 数据（OLED） | SDA | GPIO 21 |
| I2C 时钟（OLED） | SCL | GPIO 22 |
| OLED 地址 | — | 0x3C |
| 麦克风模拟输出 | AO / OUT | GPIO 35（ADC1_CH7，仅输入） |
| 按键（内部上拉，按下接 GND） | Button | GPIO 27 |
| 状态 LED | LED | GPIO 2 |

> 麦克风模块与 OLED 的 VCC 接 3.3 V，GND 共地；按键无需外接上拉电阻。
> 声级刻度的上下限（`RMS_FLOOR_COUNTS` / `RMS_CEIL_COUNTS`）、报警阈值与采样
> 窗口大小均在 `include/config.h` 中调整。

## 按键操作

| 操作 | 行为 |
| --- | --- |
| 短按 | 切换声级页 / 统计页 |
| 长按 | 清零保持峰值 |

## 目录结构

```
SoundScope/
├── include/
│   ├── config.h             # 引脚、ADC 刻度、阈值、时序与设备标识
│   ├── mic_sensor.h         # 麦克风 ADC 采样窗口与 RMS 驱动
│   ├── level_meter.h        # 声级映射、峰值保持、EMA 平均与报警判定
│   ├── button_input.h        # 防抖按键与短按 / 长按事件
│   ├── led_indicator.h      # 非阻塞状态 LED 指示
│   ├── oled_display.h       # 自绘 SSD1306 驱动与帧缓冲图元
│   └── serial_logger.h      # 串口 JSON 遥测输出
├── src/
│   ├── main.cpp
│   ├── mic_sensor.cpp
│   ├── level_meter.cpp
│   ├── button_input.cpp
│   ├── led_indicator.cpp
│   ├── oled_display.cpp
│   └── serial_logger.cpp
├── tools/
│   ├── soundscope_monitor.py # 串口 JSON 监控 → CSV 记录脚本
│   └── requirements.txt
├── platformio.ini
├── README.md
└── .gitignore
```

## 构建与烧录

```bash
pio run                 # 编译固件
pio run -t upload       # 烧录到开发板
pio device monitor      # 串口监视，115200 波特率
```

## Python 监控工具

```bash
pip install -r tools/requirements.txt
python3 tools/soundscope_monitor.py --port /dev/ttyUSB0
python3 tools/soundscope_monitor.py --port /dev/ttyUSB0 --log soundscope.csv
```

CSV 列：`uptime_ms,level,peak,avg,alarm,fault,windows`。

## 串口 JSON 示例

```json
{
  "device": "soundscope-01",
  "uptime_ms": 12480,
  "level": 43.0,
  "peak": 71.0,
  "avg": 38.5,
  "alarm": false,
  "fault": false,
  "windows": 62
}
```

## 与其他项目的区分

- **DeskMeter**：内部温度 + 光敏电阻光照监测；本项目以麦克风声级为核心传感量，
  不含温度或光照采集。
- **PresenceDesk**：PIR 人体在位检测；本项目不含运动 / 人体感应传感器。
- **VibeDesk**：ADXL345 振动与倾角监测；本项目不含加速度计、姿态或倾角计算。
- **PulseDeck**：电容触摸 + WS2812B LED 动画；本项目不含触摸输入、灯带或动画引擎。

## 说明

- 本工程为 AI 从零原创实现，未搬运现成开源仓库源码。
- 固件不依赖第三方 Arduino 库；OLED 通过原始 I2C 寄存器驱动，字形为内置精简
  5×7 点阵。
- 工程内不包含任何 Wi-Fi、MQTT 或网络相关模块；`.pio/` 构建缓存与固件二进制
  不提交到仓库。
- License: MIT（见仓库根目录 `LICENSE`）。
