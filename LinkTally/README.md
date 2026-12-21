# LinkTally

局域网工位状态灯与按键上报终端（联网控制方向）。ESP32 接入办公室 Wi-Fi，
用一颗 RGB LED 显示当前工位状态，按键在本地切换状态并把按压事件广播到
局域网；远端工具通过 HTTP API 与 UDP 命令报文读取状态、远程切换状态。

## 功能

- **本地按键**：短按循环切换状态，长按直接置为离线；按键事件计数并随状态包上报。
- **状态灯**：RGB LED 按状态显色（绿=空闲、红=忙碌、琥珀=离开、蓝=离线）。
- **HTTP 控制接口**
  - `GET /`          状态页面（自动刷新）
  - `GET /status`    JSON 状态
  - `POST /state?state=available|busy|away|offline` 远程设置状态
- **UDP 通道**
  - 每 5 秒向广播地址 `50000` 端口发送状态 JSON；按键切换后立即补发。
  - 监听 `50001` 端口的远程命令（`state=busy` 或 JSON `{"state":"busy"}`），
    处理后把当前状态回送给发送方。
- 无第三方固件库依赖，仅使用 Arduino-ESP32 核心自带的 WiFi / WebServer / UDP。

## 硬件接线（esp32dev）

| 功能 | ESP32 引脚 | 说明 |
| --- | --- | --- |
| LED 红 | GPIO 25 | 共阳/共阴按实际模组调整电平 |
| LED 绿 | GPIO 26 | |
| LED 蓝 | GPIO 27 | |
| 按键 | GPIO 4 | 按键接 GND，内部上拉（GPIO34-39 无内部上拉，勿用） |

引脚与 Wi-Fi 凭证在 `include/config.h` 中修改。

## 状态定义

| 状态名 | 符号 | 颜色 | 含义 |
| --- | --- | --- | --- |
| Available | `available` | 绿 | 工位空闲，可沟通 |
| Busy | `busy` | 红 | 正在专注 / 会议，勿扰 |
| Away | `away` | 琥珀 | 短暂离开工位 |
| Offline | `offline` | 蓝 | 长时间离开 / 终端挂起 |

## 目录结构

```
LinkTally/
├── include/
│   ├── config.h          # Wi-Fi、引脚、端口配置
│   ├── tally_state.h    # 状态模型
│   ├── status_light.h    # RGB LED 驱动
│   ├── button.h          # 防抖按键
│   └── tally_network.h   # HTTP + UDP 网络层
├── src/
│   ├── main.cpp
│   ├── tally_state.cpp
│   ├── status_light.cpp
│   ├── button.cpp
│   └── tally_network.cpp
├── tools/
│   ├── linktally_monitor.py   # 局域网发现 / 状态读取 / 远程控制脚本
│   └── requirements.txt
├── platformio.ini
├── README.md
└── .gitignore
```

## 构建与烧录

```bash
pio run                 # 编译
pio run -t upload        # 烧录（连接串口后）
pio device monitor      # 查看串口日志
```

## Python 监控工具

```bash
pip install -r tools/requirements.txt

python tools/linktally_monitor.py discover          # 发现局域网终端
python tools/linktally_monitor.py listen            # 流式接收状态广播
python tools/linktally_monitor.py status 192.168.1.20
python tools/linktally_monitor.py set 192.168.1.20 busy
```

## 状态 JSON 示例

```json
{
  "device": "linktally-01",
  "ip": "192.168.1.20",
  "state": "busy",
  "label": "Busy",
  "presses": 7,
  "uptime_ms": 184230,
  "rssi": -58
}
```
