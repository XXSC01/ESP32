# PanTilt — ESP32 双轴舵机定位平台

PanTilt 是一个纯本地运行的双轴舵机桌面平台：按键调整偏航（yaw）和俯仰（pitch）目标角度，舵机由 ESP32 LEDC 输出 PWM 驱动，固件平滑靠近目标角度，并把上次的目标角度保存到 NVS，掉电后恢复。项目不依赖 Wi-Fi、蓝牙、电机驱动桥、超声波测距、IMU 或显示屏。

## 功能

- **双轴角度控制**：yaw 左右、pitch 上下，角度限制在 0–180°，中心位置为 90°。
- **平滑运动**：当前角度按固定步长靠近目标角度，避免舵机瞬间大跳。
- **本地按键输入**：四个方向按键加一个复位按键，按键消抖，复位按键可回到中心位置。
- **状态指示**：运动中 LED 闪烁；空闲时常灭；到达机械边界时进入边界提示状态。
- **掉电保存**：目标 yaw/pitch 存入 NVS；读取失败时回退到中心位置，不阻塞启动。
- **串口遥测**：每 250 ms 输出一行 JSON，Python 监控脚本可打印角度并可选落盘 CSV。

## 工程结构

```
PanTilt/
├── platformio.ini
├── README.md
├── .gitignore
├── include/
│   ├── config.h
│   ├── angle_model.h
│   ├── servo_platform.h
│   ├── input_control.h
│   ├── status_led.h
│   ├── storage_nvs.h
│   └── serial_telemetry.h
├── src/
│   ├── main.cpp
│   ├── angle_model.cpp
│   ├── servo_platform.cpp
│   ├── input_control.cpp
│   ├── status_led.cpp
│   ├── storage_nvs.cpp
│   └── serial_telemetry.cpp
└── tools/
    ├── pantilt_monitor.py
    └── requirements.txt
```

## 接线

| ESP32 引脚 | 外设 | 说明 |
|---|---|---|
| GPIO25 | yaw 舵机信号线 | 舵机电源接 5V，GND 与 ESP32 共地 |
| GPIO26 | pitch 舵机信号线 | 同上 |
| GPIO4 | 偏航左按键 | 按键另一端接 GND，内部上拉 |
| GPIO5 | 偏航右按键 | 同上 |
| GPIO18 | 俯仰上按键 | 同上 |
| GPIO19 | 俯仰下按键 | 同上 |
| GPIO13 | 复位按键 | 回到 90° 中心位置 |
| GPIO2 | 状态 LED | 板载 LED；无可用 LED 时在 `config.h` 设为 -1 |

> 舵机电流较大时使用独立 5V 电源；不要从 ESP32 3.3V 引脚给舵机供电。首次上电先确认支架不会撞到限位结构。

## 编译与监控

```bash
pio run
pio device monitor -b 115200
```

串口监控脚本：

```bash
pip install -r tools/requirements.txt
python3 tools/pantilt_monitor.py --port /dev/ttyUSB0 --baud 115200 --log pantilt.csv
```

## 与仓库其他项目的区分

- **TinyRacer**：超声波避障差速遥控小车，含电机和运动控制；PanTilt 只驱动两个定位舵机，不含车轮、超声波或遥控指令。
- **VibeDesk**：ADXL345 倾角与振动监测；PanTilt 不采集姿态数据。
- **LinkTally / CallBell**：局域网状态或呼叫通信；PanTilt 无网络协议栈。
- **PulseDeck**：离线触摸 LED 面板；PanTilt 的输出是舵机角度，不是灯效动画。

## 许可

根目录仓库保留 MIT LICENSE；本工程源码作为仓库整体的一部分发布。
