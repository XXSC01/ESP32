# PulseDeck

ESP32 离线电容触摸 + WS2812B LED 节奏面板：TTP229 16 路触摸输入驱动呼吸、追逐、闪烁、节拍脉冲四种动画；光敏电阻在暗光环境自动压低亮度，按键切换动画、长按冻结/恢复。不使用 Wi-Fi，不提供网页面板。

## 功能

- **Breath（呼吸）**：整条灯带按正弦相位统一缓变，色相跟随触摸通道。
- **Chase（追逐）**：光点沿灯带循环移动，起点偏移跟随最近触摸通道。
- **Blink（闪烁）**：灯带左右分段交替亮灭。
- **Pulse（节拍脉冲）**：最近触摸通道在对应灯位触发一次扩散衰减波纹，结束后回到静态底光。
- 环境光自适应：暗光或 LDR 采样故障时退回最低亮度；触摸去抖、动画非阻塞调度、蜂鸣器短提示。

## 硬件接线

| ESP32 GPIO | 外设 | 说明 |
|---|---|---|
| GPIO18 | TTP229 SDO（数据输出） | 模块数据 -> ESP32 输入 |
| GPIO19 | TTP229 SCL（串行时钟） | ESP32 输出时钟读取模块 |
| GPIO23 | WS2812B DIN | 灯带数据输入；串 100Ω 电阻，输入端并 220µF 电容 |
| GPIO34 | LDR 分压信号 | ADC1_CH6，仅输入 |
| GPIO21 | OLED SDA | I2C 数据线 |
| GPIO22 | OLED SCL | I2C 时钟线 |
| GPIO13 | 有源蜂鸣器 | 触摸/事件短提示 |
| GPIO4 | 模式切换按键 | 另一端接 GND，内部上拉 |
| GPIO5 | 冻结/恢复按键 | 另一端接 GND，内部上拉 |

> 灯带按每颗 WS2812B 满色约 60mA 估算电流；16 颗以上建议独立 5V 电源，灯带 GND 必须与 ESP32 共地，不要从 3.3V 引脚取灯带电流。TTP229 模块若焊盘配置为高电平有效，把 `config.h` 中 `TOUCH_ACTIVE_LOW` 改为 `false`。

## 工程结构

```
PulseDeck/
├── platformio.ini
├── README.md
├── include/
│   ├── config.h
│   ├── touch_matrix.h
│   ├── led_strip.h
│   ├── light_sensor.h
│   ├── animation_engine.h
│   ├── panel_display.h
│   └── button_input.h
├── src/
│   ├── main.cpp
│   ├── touch_matrix.cpp
│   ├── led_strip.cpp
│   ├── light_sensor.cpp
│   ├── animation_engine.cpp
│   ├── panel_display.cpp
│   └── button_input.cpp
└── tools/
    ├── deck_monitor.py
    └── requirements.txt
```

## 构建与测试

PlatformIO：`pio run`；烧录：`pio run -t upload`；串口监视：`pio device monitor`。

1. 先不接灯带，编译烧录后打开串口，确认 TTP229 通道号、LDR ADC 值和按键读取正常。
2. 接灯带后低亮度测试呼吸动画，核对 LED 颜色顺序（RGB/GRB）与触摸通道、灯位对应关系；颜色错位时在 LED 抽象层调换颜色通道顺序。
3. 依次测试追逐、闪烁、节拍脉冲；验证暗光自动降亮度、长按冻结、释放后恢复。
4. 灯带供电不足、触摸模块掉线或 ADC 采样异常时，固件保持低亮度静态底光。

## 与其他项目的区分

- **DeskPulse**：环境传感器采集 + 桌面显示提醒；本项目以触摸输入和 LED 动画输出为核心。
- **RelayPulse**：局域网四路继电器定时控制与 Web 面板；本项目不含继电器、网页或网络控制。
- **TiltCart**：IMU/超声波差速运动小车；本项目不含电机、姿态传感器、超声波和运动控制。
