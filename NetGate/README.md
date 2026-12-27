# NetGate

局域网四路继电器控制门（联网控制方向）。ESP32 接入办公室 Wi-Fi，通过
本地按键、内置网页面板或远端 HTTP API / UDP 命令控制四路继电器输出；
每路开关状态断电后由 NVS 恢复，支持定时自动关闭。

## 功能

- **四路独立继电器**：非阻塞毫秒定时，主循环不使用 `delay()` 阻塞定时。
- **控制动作**：`on` 开启（可带秒级定时自动关闭）、`off` 关闭、`toggle` 翻转。
- **本地按键**：短按翻转第 0 路；长按（1.5 秒）关闭全部通道。
- **掉电保存**：各通道开关状态写入 NVS，重启后恢复；定时倒计时不持久化。
- **HTTP 控制接口**
  - `GET  /`          状态页面（自动刷新，带每路开关按钮）
  - `GET  /status`   JSON 状态
  - `POST /channel?n=<0..3>&action=on|off|toggle&seconds=<秒>` 远程控制单路
  - `POST /alloff`    关闭全部通道
- **UDP 通道**
  - 每 2 秒向广播地址 `50020` 端口发送状态 JSON；控制动作后立即补发。
  - 监听 `50021` 端口的远程命令，处理后把当前状态 JSON 回送给发送方。
  - 命令格式：纯文本 `on 0` / `off 1` / `toggle 2` / `on 0 60` / `alloff`，
    或 JSON `{"channel":0,"action":"on","seconds":60}`。
- **Wi-Fi 自愈**：掉线后按间隔非阻塞重连；离线状态下本地按键控制仍然有效。
- 无第三方固件库依赖，仅使用 Arduino-ESP32 核心自带的 WiFi / WebServer / UDP / Preferences。

## 硬件接线（esp32dev）

| 功能 | ESP32 引脚 | 说明 |
| --- | --- | --- |
| 继电器通道 0 | GPIO 26 | 多数继电器模块低电平导通；电平在 `include/config.h` 调整 |
| 继电器通道 1 | GPIO 25 | |
| 继电器通道 2 | GPIO 33 | |
| 继电器通道 3 | GPIO 32 | |
| 按键 | GPIO 14 | 按键接 GND，内部上拉（GPIO34-39 无内部上拉，勿用） |
| 状态 LED | GPIO 2 | 离线常灭，联网后慢闪 |

> 继电器模块多为隔离输出侧；强电回路请按规范另行接线并做好绝缘，
> 固件只负责 ESP32 侧的 GPIO 电平驱动。

引脚、继电器有效电平与 Wi-Fi 凭证在 `include/config.h` 中修改。

## 目录结构

```
NetGate/
├── include/
│   ├── config.h           # Wi-Fi、引脚、端口、NVS 配置
│   ├── relay_channel.h     # 单路继电器状态与倒计时
│   ├── gate_state.h        # 通道模型、NVS 持久化、状态 JSON
│   ├── button.h            # 防抖按键（短按 / 长按）
│   └── gate_network.h      # Wi-Fi + HTTP + UDP 网络层
├── src/
│   ├── main.cpp
│   ├── relay_channel.cpp
│   ├── gate_state.cpp
│   ├── button.cpp
│   └── gate_network.cpp
├── tools/
│   ├── netgate_monitor.py   # 局域网发现 / 状态读取 / 远程控制脚本
│   └── requirements.txt
├── platformio.ini
├── README.md
└── .gitignore
```

## 构建与烧录

```bash
pio run                 # 编译
pio run -t upload       # 烧录（连接串口后）
pio device monitor      # 查看串口日志
```

## Python 监控工具

```bash
pip install -r tools/requirements.txt

python tools/netgate_monitor.py discover              # 发现局域网控制门
python tools/netgate_monitor.py listen                # 流式接收状态广播
python tools/netgate_monitor.py status 192.168.1.20
python tools/netgate_monitor.py on 192.168.1.20 0
python tools/netgate_monitor.py on 192.168.1.20 1 --seconds 60
python tools/netgate_monitor.py off 192.168.1.20 1
python tools/netgate_monitor.py toggle 192.168.1.20 2
python tools/netgate_monitor.py alloff 192.168.1.20
```

## 状态 JSON 示例

```json
{
  "device": "netgate-01",
  "ip": "192.168.1.20",
  "rssi": -58,
  "uptime_ms": 184230,
  "channels": [
    { "id": 0, "on": true,  "remaining_ms": 0 },
    { "id": 1, "on": false, "remaining_ms": 0 },
    { "id": 2, "on": false, "remaining_ms": 45000 },
    { "id": 3, "on": false, "remaining_ms": 0 }
  ]
}
```

## 许可

本子项目沿用仓库根目录 `LICENSE` 的授权条款，仓库内不重复放置许可证文件。
