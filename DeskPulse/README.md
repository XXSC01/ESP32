# DeskPulse

ESP32 工位环境状态指示灯：定时采集温度、湿度、光照，用 OLED 显示读数，用 NeoPixel 灯带颜色反馈工位状态；按键在自动环境模式和手动专注模式之间切换。

## 工程结构

```
DeskPulse/
├── platformio.ini              # PlatformIO / Arduino 构建配置
├── README.md
├── include/
│   ├── config.h                # 引脚、阈值、采样周期、I2C 地址配置
│   ├── sensors.h                # 传感器数据结构与读取接口
│   ├── led_status.h            # 状态等级与灯带映射
│   ├── display.h               # OLED 渲染接口
│   └── button.h                # 按键消抖与状态机
├── src/
│   ├── main.cpp                # 初始化、主循环、状态判定、串口输出
│   ├── sensors.cpp              # DHT22 + BH1750 读取，失败保留上次有效值
│   ├── led_status.cpp           # 状态 → RGB 颜色，呼吸/常亮
│   ├── display.cpp              # OLED 读数与模式渲染
│   └── button.cpp               # 短按识别、软件消抖
└── tools/
    ├── serial_monitor.py       # Python：串口读取 CSV、可选写日志
    ├── report.py                # Python：汇总 CSV 统计
    └── requirements.txt         # Python 依赖（pyserial）
```

## 硬件清单

| 模块 | 建议型号 / 接口 | 作用 |
|---|---|---|
| 主控 | ESP32-WROOM-32 DevKit | 读取传感器、驱动显示与灯带、处理按键 |
| 温湿度 | DHT22（单总线，GPIO4）或 SHT30（I2C） | 温度、湿度 |
| 光照 | BH1750（I2C，地址 0x23） | 环境光照度 |
| 显示屏 | SSD1306 OLED 128×64（I2C，0x3C） | 读数、模式、状态等级 |
| 状态灯 | WS2812B NeoPixel 4–8 颗（GPIO5） | 颜色状态反馈 |
| 按键 | 轻触按键 ×1（GPIO18，内部上拉） | 自动 / 专注模式切换 |
| 供电 | USB 5V；灯带较长时独立 5V 供电并共地 | 避免电流不足导致灯带抖动 |

## 状态规则

- **绿色（Comfort）**：温湿度、光照都在舒适区间；
- **黄色（MinorOff）**：单项偏离舒适区间；
- **红色（MajorOff）**：两项及以上偏离，或温度超过硬阈值；
- **蓝色（FocusMode）**：按键进入专注模式，环境采集照常运行，灯带让位给手动状态。

阈值、引脚、采样周期集中在 `include/config.h`，按实际接线修改。

## 固件构建与烧录（C/C++，PlatformIO）

1. 安装 PlatformIO Core（VS Code 插件或 CLI）；
2. 在 `DeskPulse/` 目录执行：

```bash
pio run                 # 编译
pio run -t upload       # 烧录到 ESP32
pio device monitor      # 查看串口日志
```

## Python 上位机工具

依赖安装：

```bash
pip install -r tools/requirements.txt
```

串口监听并记录 CSV：

```bash
python3 tools/serial_monitor.py --port /dev/ttyUSB0 --baud 115200 --log deskpulse.csv
```

Windows 示例：

```powershell
python tools\serial_monitor.py --port COM5 --baud 115200 --log deskpulse.csv
```

汇总历史日志：

```bash
python3 tools/report.py --input deskpulse.csv
```

串口输出格式（CSV）：

```
temp_c, humidity, light_lux, level, focus
```

`level`：0=Comfort，1=MinorOff，2=MajorOff，3=FocusMode；`focus`：1=专注模式，0=自动模式。

## 接线说明（通用参考）

- **I2C**：OLED 与 BH1750 共用 SDA（GPIO21）/ SCL（GPIO22）；
- **DHT22**：数据脚接 GPIO4，按模块要求接上拉电阻；
- **NeoPixel**：数据脚接 GPIO5，5V 与主控共地；灯带电流大时不要只靠开发板 3.3V 供电；
- **按键**：一端接 GPIO18，另一端接地；使用内部上拉，低电平为按下，代码内软件消抖；
- **电源**：开发板 USB 供电；外设较多时，外设电源与主控必须共地。

## 后续可扩展方向

- WiFi 上报数据到本地网页或 MQTT；
- 按键组合切换显示页面（当前读数 / 历史趋势）；
- 深度睡眠低功耗版本，电池供电；
- 蜂鸣器或震动提醒作为额外状态输出。

## 许可

MIT License，见仓库根目录 `LICENSE`。
