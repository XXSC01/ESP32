# RelayPulse

ESP32 局域网四路定时脉冲继电器控制器。每一路支持关闭、常通、循环脉冲和单次触发；本地按键与网页面板共用同一套通道状态机，配置和运行状态断电后由 NVS 恢复。

## 功能

- 四路独立继电器输出，非阻塞毫秒定时，不使用 `delay()`。
- 模式：`Off` 关闭、`On` 常通、`Pulse` 循环脉冲、`Single` 单次触发。
- 可配置开启时长、关闭时长、循环次数；0 表示无限循环。
- NVS 保存配置与运行状态，重启后恢复。
- 原生 HTML/CSS/JavaScript 网页面板，通过 JSON API 控制四路。
- 可选 SSD1306 OLED 显示当前状态；无 OLED 时串口仍可输出遥测。

## 硬件接线

| ESP32 GPIO | 外设 |
|---|---|
| GPIO13 | 继电器 1 |
| GPIO12 | 继电器 2 |
| GPIO14 | 继电器 3 |
| GPIO27 | 继电器 4 |
| GPIO0 | 按键 1 |
| GPIO4 | 按键 2 |
| GPIO5 | 按键 3 |
| GPIO18 | 按键 4 |
| GPIO21 | OLED SDA |
| GPIO22 | OLED SCL |

继电器模块若为低电平触发，保持 `RELAY_ACTIVE_HIGH` 为 `false`；高电平触发时改为 `true`。

## 工程结构

```
RelayPulse/
├── platformio.ini
├── README.md
├── data/index.html
├── include/
│   ├── config.h
│   ├── relay_channel.h
│   ├── settings_store.h
│   ├── button_input.h
│   ├── display_ui.h
│   └── web_server.h
├── src/
│   ├── main.cpp
│   ├── relay_channel.cpp
│   ├── settings_store.cpp
│   ├── button_input.cpp
│   ├── display_ui.cpp
│   └── web_server.cpp
└── tools/relay_monitor.py
```

## API

- `GET /api/status`：返回四路状态与配置。
- `POST /api/config`：修改某一路配置，字段含 `id`、`mode`、`enabled`、`onMs`、`offMs`、`cycleCount`。
- `POST /api/action`：动作 `start`、`single`、`stop`、`on`、`off`。

## 构建

使用 PlatformIO：`pio run`；烧录：`pio run -t upload`；串口监视：`pio device monitor`。
