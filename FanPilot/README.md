# FanPilot

联网控制方向的 ESP32 小项目：**局域网温控 PWM 风扇控制器**。ESP32 读取外置 NTC
热敏电阻的环境温度，按滞环温控算法通过 LEDC PWM 驱动风扇（经逻辑电平
MOSFET / 风扇驱动模块），同时统计风扇转速（Tach 脉冲计数）。设备接入
Wi-Fi 后提供内置网页面板、HTTP JSON API 与 UDP 广播 / 命令通道；本地按键
可循环切换模式，模式、手动占空比与目标温度写入 NVS，掉电恢复。

与仓库内其他项目的区别：

- **NetGate** 是四路继电器开关控制，只有通断与定时；FanPilot 是连续 PWM
  调速 + 温度闭环自动调节，并带转速反馈与温度采样。
- **LinkTally / CallBell** 是状态灯 / 呼叫队列类交互终端，不驱动功率执行器，
  也没有温控算法。
- **DeskMeter / RangeDesk / SoundScope / PresenceDesk** 以传感器采集和本地
  显示为主；FanPilot 的核心是远程控制与自动执行，OLED 显示不是必需项。
- **StepStage / PanTilt / DeskClaw / TinyRacer** 属于机器人 / 外设运动方向；
  FanPilot 不做位置伺服、舵机角度或车体运动。

## 功能

- **三种运行模式**
  - `off`：PWM 占空比强制为 0。
  - `manual`：占空比跟随手动设定（0–100%）。
  - `auto`：滞环温控。温度达到 `目标 + 滞环` 后按超温比例提升占空比（最低
    运行占空比 30%），降到 `目标 - 滞环` 后平滑降到 0；滞环区间内保持当前
    需求值，避免频繁启停。
- **斜坡限速**：占空比按每秒最多 12 个百分点变化，避免突然满速 / 停转。
- **传感器失效保护**：NTC 读数开路、短路或超出合理范围时，自动模式强制
  全速运行并置位 `sensor_fault`，状态 LED 常亮提示。
- **转速测量**：Tach 开漏脉冲经外部中断计数，每秒窗口换算 RPM（典型
  4-pin 风扇每转 2 个脉冲，可在 `config.h` 调整）。
- **本地按键**
  - 短按：`关闭 → 手动 → 自动 → 关闭` 循环。
  - 长按（1.2 秒）：在 `自动` 与 `关闭` 之间切换。
- **掉电保存**：模式、手动占空比、目标温度保存在 NVS（Preferences），
  重启后恢复。
- **HTTP 接口**（端口 80）
  - `GET /`：内置深色网页面板，每秒刷新状态，可切换模式、拖动占空比、
    修改目标温度，无需任何外部 CDN。
  - `GET /status`：完整 JSON 状态。
  - `POST /control`（也支持 GET 查询参数）：
    - `mode=off|manual|auto`
    - `duty=0..100`（设置占空比并自动进入手动模式）
    - `target=10..45`（目标温度，单位 °C）
    - `action=on|off`（快捷开关）
- **UDP 通道**
  - 每 2 秒向广播地址 `50030` 发送状态 JSON。
  - 监听 `50031`，支持纯文本命令（`mode auto`、`duty 60`、`target 27`、
    `status`）与最小 JSON 命令（`{"duty":60}`、`{"mode":"auto"}`、
    `{"target":27.0}`），处理后向发送方回送当前状态。
- **Wi-Fi 自愈**：掉线后每 5 秒非阻塞重连；离线时本地按键与温控逻辑仍可
  运行。
- **串口遥测**：每 500 ms 输出一行 JSON，便于 Python 脚本记录。
- 仅使用 Arduino-ESP32 核心自带的 WiFi / WebServer / UDP / Preferences /
  LEDC，无第三方库依赖。

## 硬件接线（esp32dev）

| 功能 | 模块 / 元件 | ESP32 引脚 | 说明 |
| --- | --- | --- | --- |
| 风扇 PWM | 逻辑电平 MOSFET / 风扇驱动模块信号端 | GPIO 25 | 经限流电阻接栅极；风扇独立供电，功率回路与 ESP32 共地 |
| 风扇转速 | 4-pin 风扇 Tach（开漏） | GPIO 26 | 内部上拉；若模块无输出上拉需外接 10 kΩ 上拉 |
| NTC 温度 | 100 kΩ B=3950 NTC + 10 kΩ 固定电阻分压 | GPIO 34（ADC1_CH6） | NTC 接 GND，固定电阻接 3.3 V，中点接 GPIO34 |
| 按键 | 轻触开关 | GPIO 4 | 另一端接 GND，使用内部上拉 |
| 状态 LED | LED + 限流电阻 | GPIO 2 | 离线快闪；温控散热中慢闪；传感器故障常亮 |

> 风扇 / MOSFET 的强电或大电流回路请按规范接线并做好绝缘；ESP32 只负责
> 3.3 V 逻辑电平。NTC 与风扇的参数、引脚、Wi-Fi 凭证和端口均在
> `include/config.h` 中修改。

## 按键操作

| 操作 | 行为 |
| --- | --- |
| 短按 | 关闭 → 手动 → 自动 → 关闭 循环切换 |
| 长按 1.2 秒 | 自动 ↔ 关闭（非自动状态下长按进入自动） |

## 目录结构

```
FanPilot/
├── include/
│   ├── config.h             # Wi-Fi、引脚、NTC/PWM/温控/网络/NVS 配置
│   ├── ntc_sensor.h        # NTC 采样、B 值换算与滤波
│   ├── tachometer.h        # Tach 脉冲计数与 RPM 计算
│   ├── fan_controller.h    # 模式、斜坡、滞环温控与 NVS 持久化
│   ├── button_input.h      # 防抖按键（短按 / 长按）
│   ├── led_indicator.h     # 非阻塞状态 LED
│   ├── fan_network.h       # Wi-Fi + HTTP 面板/API + UDP 通道
│   └── serial_telemetry.h  # 串口 JSON 遥测
├── src/
│   ├── main.cpp
│   ├── ntc_sensor.cpp
│   ├── tachometer.cpp
│   ├── fan_controller.cpp
│   ├── button_input.cpp
│   ├── led_indicator.cpp
│   ├── fan_network.cpp
│   └── serial_telemetry.cpp
├── tools/
│   ├── fanpilot_monitor.py # 局域网发现 / 状态 / 控制 / 记录脚本（标准库）
│   └── requirements.txt
├── platformio.ini
├── README.md
└── .gitignore
```

## 构建与烧录

```bash
pio run                 # 编译
pio run -t upload       # 烧录（连接串口后）
pio device monitor      # 查看串口日志（115200）
```

烧录前把 `include/config.h` 中的 `FP_WIFI_SSID` / `FP_WIFI_PASSWORD` 改为实际
Wi-Fi 凭证。

## Python 监控工具

脚本仅使用 Python 3 标准库，无需安装第三方包：

```bash
python3 tools/fanpilot_monitor.py discover              # UDP 发现设备
python3 tools/fanpilot_monitor.py listen                 # 监听状态广播
python3 tools/fanpilot_monitor.py status 192.168.1.20    # 读取一次状态
python3 tools/fanpilot_monitor.py watch 192.168.1.20    # 周期刷新
python3 tools/fanpilot_monitor.py watch 192.168.1.20 --csv fan.csv
python3 tools/fanpilot_monitor.py duty 192.168.1.20 60
python3 tools/fanpilot_monitor.py mode 192.168.1.20 auto
python3 tools/fanpilot_monitor.py target 192.168.1.20 27.0
```

## 状态 JSON 示例

```json
{
  "device": "fanpilot-01",
  "ip": "192.168.1.20",
  "rssi": -58,
  "uptime_ms": 184230,
  "temp_c": 27.4,
  "temp_valid": true,
  "duty": 58,
  "rpm": 1820,
  "mode": "auto",
  "target_c": 26.0,
  "cooling": true,
  "sensor_fault": false,
  "wifi": true
}
```

## 许可

本项目沿用仓库根目录 `LICENSE` 的 MITNC-1.0 双排除授权条款，仓库内不重复
放置许可证文件。

## 说明

- 本工程为 AI 从零原创实现，未搬运现成开源仓库源码。
- `.pio/` 构建缓存、固件二进制与 Python 缓存不提交到仓库。
