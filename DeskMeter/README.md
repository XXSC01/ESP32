# DeskMeter

传感器 + 显示方向的 ESP32 小项目：读取内部温度传感器与光敏电阻（LDR）
光照等级，在自绘的 SSD1306 OLED 条形面板上显示，并通过 UDP 向局域网广播
JSON 遥测数据，Python 日志脚本落地为 CSV。固件不依赖第三方库。

## 功能

- **传感采集**：ESP32 内部温度（°C）+ LDR 光照 ADC（0–100%）。
- **本地显示**：128×64 SSD1306 OLED，两条水平进度条分别表示温度与光照等级。
- **UDP 遥测**：每 10 秒广播一次 JSON 报文到局域网 `50010` 端口。
- **Python 记录器**：接收报文并追加写入 CSV（标准库实现，无第三方依赖）。

## 硬件接线（esp32dev）

| 功能 | ESP32 引脚 |
| --- | --- |
| I2C SDA | GPIO 21 |
| I2C SCL | GPIO 22 |
| OLED 地址 | 0x3C |
| LDR 模拟输入 | GPIO 34 |

## 目录结构

```
DeskMeter/
├── include/
│   ├── config.h
│   ├── indoor_sensor.h    # 内部温度 + LDR 驱动
│   ├── oled_display.h      # 自绘 SSD1306 条形面板驱动
│   └── meter_network.h     # Wi-Fi + UDP 遥测层
├── src/
│   ├── main.cpp
│   ├── indoor_sensor.cpp
│   ├── oled_display.cpp
│   └── meter_network.cpp
├── tools/
│   ├── meter_logger.py      # UDP 遥测 → CSV 记录脚本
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

## Python 日志工具

```bash
python tools/meter_logger.py --out meter.csv
python tools/meter_logger.py --out meter.csv --port 50010
```

## 遥测 JSON 示例

```json
{
  "device": "deskmeter-01",
  "ip": "192.168.1.30",
  "fault": false,
  "temp_c": 36.2,
  "light_pct": 64,
  "uptime_ms": 96210
}
```
