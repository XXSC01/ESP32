# TinyRacer

两轮差速小车机器人（机器人 / 外设方向）：H 桥驱动左右电机，HC-SR04 超声
测距支持自动避障，UDP 报文承载远端遥控指令与遥测数据。固件不依赖第三方
库，仅使用 Arduino-ESP32 核心。

## 功能

- **电机驱动**：左右两路 H 桥方向控制，前进 / 后退 / 左右原地转向 / 停止。
- **超声避障**：HC-SR04 测距；自动模式下遇障碍后退、右转、再继续前进。
- **遥控模式**：UDP 指令 `forward / backward / left / right / stop / auto / manual`。
- **遥测广播**：每 2 秒向局域网 `50003` 端口广播模式、动作与距离 JSON。

## 硬件接线（esp32dev）

| 功能 | ESP32 引脚 |
| --- | --- |
| 左电机 IN1 | GPIO 18 |
| 左电机 IN2 | GPIO 19 |
| 右电机 IN1 | GPIO 22 |
| 右电机 IN2 | GPIO 23 |
| 超声 Trig | GPIO 13 |
| 超声 Echo | GPIO 12 |

## 目录结构

```
TinyRacer/
├── include/
│   ├── config.h
│   ├── motor_driver.h
│   ├── sonar.h
│   ├── robot_controller.h
│   └── racer_network.h
├── src/
│   ├── main.cpp
│   ├── motor_driver.cpp
│   ├── sonar.cpp
│   ├── robot_controller.cpp
│   └── racer_network.cpp
├── tools/
│   ├── racer_teleop.py
│   └── requirements.txt
├── platformio.ini
├── README.md
└── .gitignore
```

## 构建与烧录

```bash
pio run
pio run -t upload
pio device monitor
```

## Python 遥控工具

```bash
python tools/racer_teleop.py 192.168.1.40
# f 前进  b 后退  l 左转  r 右转  s 停止  a 自动避障  m 手动  q 退出
```

## 遥测 JSON 示例

```json
{
  "device": "tinyracer-01",
  "ip": "192.168.1.40",
  "mode": "auto",
  "motion": "forward",
  "distance_cm": 18.6,
  "uptime_ms": 42130
}
```
