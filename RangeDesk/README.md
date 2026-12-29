# RangeDesk

传感器 + 显示方向的 ESP32 小项目：基于 HC-SR04 超声波模块测量前方物体距离，
在自绘的 SSD1306 OLED 面板上显示当前距离、接近度条形图与统计信息，并通过串口
输出 JSON 遥测供 Python 监控脚本落地为 CSV。整机纯离线运行，不连接 Wi-Fi，
外部数据通路仅为 USB 串口。

## 功能

- **测距采集**：触发 10 µs 脉冲后测量 echo 高电平宽度，按声速换算距离（cm）；
  回波超时、近距盲区（< 2 cm）或超量程（> 400 cm）判定为无效回波并标记故障。
- **滤波平滑**：5 点中值滤波抑制单次跳变，再经指数滑动平均（EMA）输出稳定距离。
- **统计记录**：记录有效采样次数、最小 / 最大距离；长按按键清零统计。
- **本地面板**：128×64 SSD1306 OLED 两页自动轮换——
  - 第 1 页：标题、当前距离（cm）、接近度条形图、READY / ALARM / FAULT 状态。
  - 第 2 页：最小距离、最大距离、累计有效采样数与状态。
- **状态指示**：距离低于接近阈值（默认 15 cm）时 LED 4 Hz 快闪报警；
  传感器回波故障时 1 Hz 慢闪；正常熄灭。非阻塞闪烁，不阻塞主循环。
- **串口遥测**：每 200 ms 输出一行 JSON；Python 脚本解析后记录为 CSV。

## 硬件接线（esp32dev）

| 功能 | 模块引脚 | ESP32 引脚 |
| --- | --- | --- |
| I2C 数据（OLED） | SDA | GPIO 21 |
| I2C 时钟（OLED） | SCL | GPIO 22 |
| OLED 地址 | — | 0x3C |
| 超声波触发 | Trig | GPIO 13 |
| 超声波回声 | Echo | GPIO 12 |
| 按键（内部上拉，按下接 GND） | Button | GPIO 27 |
| 状态 LED | LED | GPIO 2 |

> 模块与 OLED 的 VCC 接 3.3 V，GND 共地。HC-SR04 的 Echo 输出为 5 V 电平时，
> 建议经电阻分压接入 GPIO 12，避免损坏 ESP32 引脚。
> 量程上下限、接近阈值、滤波窗口与采样周期均在 `include/config.h` 中调整。

## 按键操作

| 操作 | 行为 |
| --- | --- |
| 短按 | 切换距离页 / 统计页 |
| 长按 | 清零最小 / 最大距离与采样计数 |

## 目录结构

```
RangeDesk/
├── include/
│   ├── config.h             # 引脚、量程、阈值、时序与设备标识
│   ├── ultrasonic_sensor.h   # HC-SR04 触发 / 回波测距驱动
│   ├── distance_metrics.h    # 中值滤波、EMA、统计与报警判定
│   ├── button_input.h        # 防抖按键与短按 / 长按事件
│   ├── led_indicator.h      # 非阻塞状态 LED 指示
│   ├── oled_display.h         # 自绘 SSD1306 驱动与帧缓冲图元
│   └── serial_logger.h        # 串口 JSON 遥测输出
├── src/
│   ├── main.cpp
│   ├── ultrasonic_sensor.cpp
│   ├── distance_metrics.cpp
│   ├── button_input.cpp
│   ├── led_indicator.cpp
│   ├── oled_display.cpp
│   └── serial_logger.cpp
├── tools/
│   ├── range_monitor.py       # 串口 JSON 监控 → CSV 记录脚本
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
python3 tools/range_monitor.py --port /dev/ttyUSB0
python3 tools/range_monitor.py --port /dev/ttyUSB0 --out rangedesk.csv
```

CSV 列：`uptime_ms,distance_cm,ema_cm,min_cm,max_cm,alarm,fault,samples`。

## 串口 JSON 示例

```json
{
  "device": "rangedesk-01",
  "uptime_ms": 12480,
  "distance_cm": 86.4,
  "ema_cm": 88.1,
  "min_cm": 31.2,
  "max_cm": 142.7,
  "alarm": false,
  "fault": false,
  "samples": 62
}
```

## 与其他项目的区分

- **DeskMeter**：内部温度 + 光敏电阻光照监测；本项目以超声波距离为核心传感量，
  不含温度或光照采集。
- **SoundScope**：麦克风声级监测；本项目不含麦克风或声压采集。
- **PresenceDesk**：PIR 人体在位检测；本项目为主动式距离测量，不含人体感应探头。
- **VibeDesk**：ADXL345 振动与倾角监测；本项目不含加速度计或姿态计算。
- **PulseDeck**：电容触摸 + WS2812B LED 动画；本项目不含触摸输入或灯带动画。
- **TinyRacer**：两轮电机小车，超声波仅用于自动避障并经 UDP 遥控；本项目为固定式
  距离显示面板，无电机驱动、无网络，测距结果上 OLED 并走串口 CSV。

## 说明

- 本工程为 AI 从零原创实现，未搬运现成开源仓库源码。
- 固件不依赖第三方 Arduino 库；OLED 通过原始 I2C 寄存器驱动，字形为内置精简
  5×7 点阵。
- 工程内不包含任何 Wi-Fi、MQTT 或网络相关模块；`.pio/` 构建缓存与固件二进制
  不提交到仓库。
- License: MIT（见仓库根目录 `LICENSE`）。
