# RelayPulse

ESP32 局域网四路定时脉冲继电器控制器。每一路支持关闭、常通、循环脉冲和单次触发；本地按键与网页面板共用同一套通道状态机，配置和运行状态断电后由 NVS 恢复。

## 功能

- 四路独立继电器输出，非阻塞毫秒定时，不使用 `delay()`。
- 模式：`Off` 关闭、`On` 常通、`Pulse` 循环脉冲、`Single` 单次触发。
- 可配置开启时长、关闭时长、循环次数；循环次数填 `0` 表示持续循环。
- Web 面板实时显示通道状态、输出状态、已完成循环数和剩余秒数。
- NVS 保存参数与运行状态，重启后恢复。
- 可选 SSD1306 OLED 显示四路状态；可选本地按键触发。
- 仅在局域网运行，不接入公网。

## 工程结构

```
RelayPulse/
├── platformio.ini
├── README.md
├── include/
│   ├── config.h            # 引脚、时长限制、Wi-Fi、NVS 配置
│   ├── relay_channel.h      # 通道配置、运行时状态与状态机
│   ├── settings_store.h     # NVS 读写
│   ├── button_input.h       # 按键消抖
│   ├── display_ui.h         # OLED 渲染接口
│   └── web_server.h         # Web 路由与 JSON 接口
├── src/
│   ├── main.cpp             # 初始化、主循环、按键与 Web 调度
│   ├── relay_channel.cpp
│   ├── settings_store.cpp
│   ├── button_input.cpp
│   ├── display_ui.cpp
│   └── web_server.cpp
├── data/
│   └── index.html           # 原生 HTML/CSS/JS 面板，SPIFFS 加载
└── tools/
    ├── relay_monitor.py     # 串口监控与可选 CSV 日志
    └── requirements.txt
```

## 接线

| ESP32 引脚 | 继电器模块 | 说明 |
|---|---|---|
| GPIO13 | IN1 | 通道 1 |
| GPIO12 | IN2 | 通道 2 |
| GPIO14 | IN3 | 通道 3 |
| GPIO27 | IN4 | 通道 4 |
| 5V / 外部 5V | VCC | 按继电器模块电压要求供电 |
| GND | GND | ESP32 与外部负载电源必须共地 |

可选按键：一端接 `GPIO0/4/5/18`，另一端接 GND，使用内部上拉。
可选 OLED：SDA→GPIO21，SCL→GPIO22，地址默认 `0x3C`。

> 强电负载必须由继电器触点侧独立供电；ESP32 只提供控制信号。强电接线需断电操作并做好绝缘。

## 配置与编译

1. 修改 `include/config.h`：
   - `WIFI_SSID`、`WIFI_PASSWORD`：局域网 Wi-Fi。
   - `RELAY_ACTIVE_HIGH`：按模块触发电平选择；多数低电平触发模块保持 `false`。
   - 按键或 OLED 不用时，可把对应引脚设为 `-1`，或在 `config.h` 关闭 `USE_OLED`。
2. PlatformIO 编译并烧录：

```bash
pio run
pio run -t upload
pio device monitor
```

3. 串口查看 ESP32 获取到的局域网 IP；手机或电脑连接同一 Wi-Fi，浏览器打开该 IP。

## Web 接口

- `GET /api/status`：返回四路配置、状态、输出、循环数和剩余时间。
- `POST /api/config`：修改通道参数。JSON 示例：

```json
{
  "id": 0,
  "mode": 2,
  "onMs": 1000,
  "offMs": 1000,
  "cycleCount": 0,
  "enabled": true
}
```

- `POST /api/action`：`start` 启动循环，`single` 单次触发，`stop` 停止，`on`/`off` 直接切换常通/关闭。

## 安全边界

- 固件只控制继电器信号和本地局域网 Web 接口，不实现提权、绕过签名或其他系统破解功能。
- 继电器触点侧负载应按电压、电流单独选型；感性负载需按模块说明配置续流保护。
- 首次上电前先断开负载，确认四路输出状态与接线无误后再接负载。
