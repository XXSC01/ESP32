# DeskClaw — ESP32 离线双舵机桌面机械爪终端

DeskClaw 是一个纯本地运行的桌面双舵机机械爪终端：一只舵机控制夹爪开合，另一只舵机控制腕部俯仰。按键切换夹爪开合、步进调整腕部角度，SSD1306 OLED 显示当前姿态，RGB LED 与无源蜂鸣器给出状态反馈，串口周期性输出 CSV 遥测，Python 监控脚本可实时查看并落盘。

项目不依赖 Wi-Fi、蓝牙、MQTT、超声波测距、IMU、电机驱动桥或闭环轮式小车运动；与仓库中的 TinyRacer（超声波避障 UDP 遥控小车）方向明确区分：DeskClaw 是固定桌面姿态终端，没有车轮、底盘运动控制和远程通信。

## 功能

- **夹爪开合**：按键在张开（OPEN）与收拢（SHUT）之间切换，夹爪舵机平滑靠近目标角度。
- **腕部俯仰**：上/下按键以固定步长调整腕部目标角度，范围限制在 30°–150°，居中 90°。
- **平滑运动**：当前角度按固定步长靠近目标角度，避免舵机瞬间大跳；运动状态实时标记。
- **OLED 姿态显示**：128×64 SSD1306 屏幕显示夹爪状态、腕部角度与运动/空闲状态，驱动直接基于内置 Wire（I2C）实现。
- **声光反馈**：RGB LED 在运动中呈琥珀色、张开静止呈绿色、收拢静止呈红色；蜂鸣器在夹爪切换时长鸣短音、腕部步进时发出短滴答，全程非阻塞定时。
- **串口 CSV 遥测**：启动输出表头，动作事件立即上报，之后每 250 ms 输出一行 `tick`；字段为 `uptime_ms,event,grip_state,grip_angle,wrist_angle,moving`。

## 工程结构

```
DeskClaw/
├── platformio.ini
├── README.md
├── .gitignore
├── include/
│   ├── config.h
│   ├── gripper_model.h
│   ├── servo_link.h
│   ├── button_panel.h
│   ├── oled_screen.h
│   ├── feedback_panel.h
│   └── telemetry.h
├── src/
│   ├── main.cpp
│   ├── gripper_model.cpp
│   ├── servo_link.cpp
│   ├── button_panel.cpp
│   ├── oled_screen.cpp
│   ├── feedback_panel.cpp
│   └── telemetry.cpp
└── tools/
    ├── deskclaw_monitor.py
    └── requirements.txt
```

## 接线

| ESP32 引脚 | 外设 | 说明 |
|---|---|---|
| GPIO25 | 夹爪舵机信号线 | 舵机电源接 5V，GND 与 ESP32 共地 |
| GPIO26 | 腕部舵机信号线 | 同上 |
| GPIO4 | 夹爪切换按键 | 按键另一端接 GND，内部上拉 |
| GPIO5 | 腕部上仰按键 | 同上 |
| GPIO18 | 腕部下俯按键 | 同上 |
| GPIO13 | RGB LED 红色通道 | 共阴 RGB，高电平点亮 |
| GPIO14 | RGB LED 绿色通道 | 同上 |
| GPIO19 | RGB LED 蓝色通道 | 同上 |
| GPIO27 | 无源蜂鸣器 | 数字电平驱动，非阻塞定时 |
| GPIO21 | OLED I2C SDA | SSD1306，地址 0x3C |
| GPIO22 | OLED I2C SCL | 同上 |

> 舵机电流较大时请使用独立 5V 电源，不要从 ESP32 3.3V 引脚给舵机供电；首次上电先确认夹爪支架与腕部结构不会撞到限位。GPIO34–39 为输入专用且无内部上拉，本项目未使用。

## 编译与监控

```bash
# 编译固件
pio run

# 串口监控（也可使用 PlatformIO 内置 monitor）
pip install -r tools/requirements.txt
python3 tools/deskclaw_monitor.py --port /dev/ttyUSB0 --baud 115200

# 可选：同时把遥测保存为 CSV
python3 tools/deskclaw_monitor.py --port /dev/ttyUSB0 --log deskclaw.csv
```

## 实现说明

- 舵机 PWM 由 ESP32 LEDC 外设输出（50 Hz、10 位分辨率），未引入第三方舵机库。
- 姿态状态机（`gripper_model`）与引脚驱动分离：模型只负责目标/当前角度与平滑运动，其余模块读取模型状态。
- 全部源码为本项目原创编写，未复制现成开源仓库代码；`.pio/` 构建缓存不纳入版本控制。
