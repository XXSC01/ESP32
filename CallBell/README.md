# CallBell

联网控制方向的 ESP32 小项目：纯局域网桌面**呼叫铃 + 消息队列终端**。本地按键或远程 HTTP / UDP 请求把呼叫消息压入 FIFO 队列，
OLED、RGB 灯和蜂鸣器提示待处理呼叫；按键或远程请求确认（ACK）后移出队首消息。终端加入本地 Wi-Fi，对外提供 HTTP 控制接口与
UDP 广播 / 命令通道，Python 监控脚本可在局域网内发现、查看、呼叫和确认终端。

## 功能

- **FIFO 呼叫队列**：每条消息携带单调递增序号、来源标签、消息文本与存活时长；队列容量 8，满员时新呼叫被拒绝并返回错误。
- **队列确认（ACK）**：本地短按确认队首，或远程按序号确认指定消息；确认后的消息从待处理队列移除。
- **NVS 持久化**：静音开关、设备名称与最后序号保存在 Preferences 中，掉电不丢失；序号重启后继续递增。
- **OLED 面板**：128×64 SSD1306 两个屏幕——队列概览（待处理数量、来源、文本、序号 / 时长、状态）与设置页（设备名、静音、IP、待处理数）。
- **状态指示**：空闲 RGB 绿灯常亮；有待处理呼叫时红灯闪烁；蜂鸣器非阻塞间歇短鸣，静音后关闭声音。
- **网络接口**：STA 模式连接 Wi-Fi；HTTP 提供 `/status`、`/queue`、`/bell`、`/ack`；UDP 广播状态到 50010 端口，远程命令从 50011 端口进入。
- **串口遥测**：每 200 ms 输出一行 JSON，便于串口日志排查。

## 硬件接线（esp32dev）

| 功能 | 模块引脚 | ESP32 引脚 |
| --- | --- | --- |
| I2C 数据（OLED） | SDA | GPIO 21 |
| I2C 时钟（OLED） | SCL | GPIO 22 |
| OLED 地址 | — | 0x3C |
| RGB 红 / 绿 / 蓝 | R / G / B | GPIO 25 / 26 / 27 |
| 有源蜂鸣器 | Buzzer | GPIO 32 |
| 按键（内部上拉，按下接 GND） | Button | GPIO 4 |

> OLED 与 RGB 的 VCC 接 3.3 V，GND 共地；按键无需外接上拉电阻。
> Wi-Fi 账号密码、引脚、队列容量与端口均在 `include/config.h` 中修改。

## 按键操作

| 操作 | 队列概览屏 | 设置屏 |
| --- | --- | --- |
| 短按 | 确认队首呼叫 | 返回队列概览屏 |
| 长按 | 切换静音 / 取消静音（持久化到 NVS） | 同左 |

## 网络接口

| 方法 | 路径 | 说明 |
| --- | --- | --- |
| GET | `/status` | 终端完整状态 JSON（设备名、IP、RSSI、静音、队列状态） |
| GET | `/queue` | 待处理消息数组 JSON |
| POST / GET | `/bell?source=desk&text=help` | 入队一条呼叫消息，返回 `{ok, seq}` |
| POST / GET | `/ack?seq=1` | 确认指定序号；省略 `seq` 时确认队首 |

UDP 命令报文（纯文本，空格分隔键值对）：

- `bell source=desk text=help`：远程入队；
- `ack seq=1`：确认指定序号；`ack`：确认队首；
- `mute on` / `mute off`：切换静音。

## 目录结构

```
CallBell/
├── include/
│   ├── config.h            # 引脚、端口、队列容量、NVS 键与时序配置
│   ├── bell_queue.h       # FIFO 呼叫队列模型
│   ├── bell_settings.h     # NVS 持久化设置（静音、名称、序号）
│   ├── rgb_indicator.h      # RGB 状态灯指示
│   ├── buzzer.h            # 非阻塞蜂鸣器报警
│   ├── button_input.h       # 防抖按键与短按 / 长按事件
│   ├── oled_display.h       # 自绘 SSD1306 面板驱动（无第三方图形库）
│   ├── panel_view.h         # 屏幕状态机与各界面渲染
│   └── bell_network.h       # Wi-Fi、HTTP API 与 UDP 广播 / 命令通道
├── src/
│   ├── main.cpp
│   ├── bell_queue.cpp
│   ├── bell_settings.cpp
│   ├── rgb_indicator.cpp
│   ├── buzzer.cpp
│   ├── button_input.cpp
│   ├── oled_display.cpp
│   ├── panel_view.cpp
│   └── bell_network.cpp
├── tools/
│   ├── callbell_monitor.py  # 局域网发现 / 状态 / 队列 / 呼叫 / 确认脚本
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

固件不依赖第三方 Arduino 库；Wi-Fi、WebServer、UDP、Preferences 与 I2C 均由 Arduino-ESP32 核心提供。

## Python 监控工具

```bash
pip install -r tools/requirements.txt

python3 tools/callbell_monitor.py discover
python3 tools/callbell_monitor.py listen
python3 tools/callbell_monitor.py status 192.168.1.20
python3 tools/callbell_monitor.py queue 192.168.1.20
python3 tools/callbell_monitor.py ring 192.168.1.20 --source desk --text "help"
python3 tools/callbell_monitor.py ack 192.168.1.20 --seq 1
```

## 串口 JSON 示例

```json
{
  "uptime_ms": 12480,
  "pending": 1,
  "capacity": 8,
  "muted": false,
  "wifi": true,
  "seq": 3,
  "source": "desk",
  "text": "help"
}
```

`/status` 返回的完整状态对象：

```json
{
  "device": "callbell-01",
  "ip": "192.168.1.20",
  "rssi": -58,
  "uptime_ms": 12480,
  "muted": false,
  "pending": 1,
  "capacity": 8,
  "seq": 3,
  "source": "desk",
  "text": "help"
}
```

## 说明

- 本工程为 AI 从零原创实现，未搬运现成开源仓库源码。
- `.pio/` 构建缓存不提交到仓库；工程内不包含任何与 ESP32 无关的杂项文件。
