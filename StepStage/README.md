# StepStage

机器人 / 外设方向的 ESP32 小项目：**单轴步进电机定位滑台**。28BYJ-48 步进电机经 ULN2003 四相驱动器带动滑台在两个机械限位开关之间移动；按键按固定步长推动目标位置，Home 键触发回零，碰到原点开关后位置计数器清零。当前位置掉电后由 NVS 恢复，串口周期性输出 JSON 遥测，Python 监控脚本可实时查看并落盘为 CSV。整机纯本地运行，不连接 Wi-Fi，不提供网络接口。

## 功能

- **半步进相位驱动**：八拍半步序列直接由 GPIO 输出，不依赖第三方电机库；每个相位按固定间隔切换，主循环非阻塞调度，不使用 `delay()`。
- **目标位置模式**：固件维护当前位置与目标位置；每次更新朝目标最多走半步，长距离移动被拆成连续小步，限位到达后自动停止。
- **按键点动**：`+` / `−` 键把目标位置增加 / 减少一个步长（`SS_JOG_STEPS`），范围限制在软件行程区间内。
- **回零定位**：Home 键启动回零运行；碰到原点限位开关后位置计数器归零；原点开关已处于触发状态时按下 Home 立即清零。
- **限位保护**：两端限位开关分别阻挡前进 / 后退方向的越程；两个开关同时触发判定为故障，停止运动并由 LED 快闪提示。
- **掉电保存**：位置在每次运动停止后写入 NVS，重启后恢复并钳制到有效行程内。
- **串口遥测**：每 250 ms 输出一行 JSON；Python 脚本解析后可记录为 CSV。

## 硬件接线（esp32dev）

| 功能 | 模块引脚 | ESP32 引脚 |
| --- | --- | --- |
| 步进驱动 IN1 | ULN2003 IN1 | GPIO 13 |
| 步进驱动 IN2 | ULN2003 IN2 | GPIO 12 |
| 步进驱动 IN3 | ULN2003 IN3 | GPIO 14 |
| 步进驱动 IN4 | ULN2003 IN4 | GPIO 27 |
| 原点限位开关 | SW（接 GND） | GPIO 34（仅输入，内部上拉） |
| 远端限位开关 | SW（接 GND） | GPIO 35（仅输入，内部上拉） |
| 点动 + 按键 | Button（接 GND） | GPIO 26 |
| 点动 − 按键 | Button（接 GND） | GPIO 25 |
| 回零按键 | Button（接 GND） | GPIO 33 |
| 状态 LED | LED | GPIO 2 |

> 步进电机与 ULN2003 使用外部 5 V 供电，ESP32、驱动器与限位开关必须共地；按键与限位开关无需外接上拉电阻。相位间隔、点动步长、行程范围与去抖时间均在 `include/config.h` 中调整。

## 按键操作

| 操作 | 行为 |
| --- | --- |
| 短按 `+` | 目标位置向远端增加一个点动步长 |
| 短按 `−` | 目标位置向原点减少一个点动步长 |
| 短按 Home | 启动回零运行；到达原点开关后位置归零 |

## 目录结构

```
StepStage/
├── include/
│   ├── config.h             # 引脚、行程、相位间隔、阈值与时序配置
│   ├── stepper_driver.h      # 半步相位序列与 GPIO 驱动
│   ├── stage_controller.h    # 位置模型、运动调度、限位与回零逻辑
│   ├── button_input.h        # 防抖按键与短按事件
│   ├── led_indicator.h       # 非阻塞状态 LED 指示
│   └── serial_logger.h       # 串口 JSON 遥测输出
├── src/
│   ├── main.cpp
│   ├── stepper_driver.cpp
│   ├── stage_controller.cpp
│   ├── button_input.cpp
│   ├── led_indicator.cpp
│   └── serial_logger.cpp
├── tools/
│   ├── stepstage_monitor.py  # 串口 JSON 监控 → CSV 记录脚本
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
python3 tools/stepstage_monitor.py --port /dev/ttyUSB0
python3 tools/stepstage_monitor.py --port /dev/ttyUSB0 --log stepstage.csv
```

CSV 列：`uptime_ms,position,target,moving,direction,home_hit,far_hit,fault,homing,steps_moved,led`。

## 串口 JSON 示例

```json
{
  "device": "stepstage-01",
  "uptime_ms": 12480,
  "position": 600,
  "target": 800,
  "moving": true,
  "direction": "forward",
  "home_hit": false,
  "far_hit": false,
  "fault": false,
  "homing": false,
  "steps_moved": 612,
  "led": "moving"
}
```

## 与其他项目的区分

- **DeskClaw / PanTilt**：SG90 类角度舵机，由 LEDC PWM 控制角度；本项目使用步进电机半步脉冲序列，位置以步数计数，不含舵机 PWM 与角度换算。
- **TinyRacer**：H 桥驱动直流减速电机的差速小车，带超声波避障与 UDP 遥控；本项目是固定单轴滑台，没有车轮、底盘运动、超声波测距或网络通信。
- **DeskMeter / RangeDesk / VibeDesk / SoundScope / PresenceDesk / PulseDeck**：传感器采集 + 本地显示方向；本项目不采集环境量，也不带 OLED 面板。

## 说明

- 本工程为 AI 从零原创实现，未搬运现成开源仓库源码。
- 固件不依赖第三方 Arduino 库；仅使用 Arduino-ESP32 核心与内置 `Preferences`（NVS）。
- 工程内不包含任何 Wi-Fi、MQTT 或网络相关模块；`.pio/` 构建缓存、固件二进制与 Python 缓存不提交到仓库。
- License: MIT（见仓库根目录 `LICENSE`）。
