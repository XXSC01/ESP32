# VibeDesk

传感器 + 显示方向的 ESP32 小项目：基于 **ADXL345 三轴加速度计**的桌面振动与倾角本地监测面板。
整机**纯离线运行**——不连接 Wi-Fi，不使用 MQTT 或任何网络协议，状态与阈值只保留在本地
OLED、LED、蜂鸣器和 NVS 中，外部数据通路仅为 USB 串口。

## 功能

- **振动监测**：扣除缓慢漂移的重力基线后，对残差加速度做滑动窗口 RMS，得到振动幅值（g）。
- **倾角监测**：由重力投影计算 roll / pitch 角度与综合倾角（度），桌面倾斜超限即报警。
- **本地面板**：128×64 SSD1306 OLED 三个屏幕——振动幅值、倾角信息、阈值设置。
- **NVS 持久化**：振动阈值、倾角阈值与静音开关保存在 Preferences 中，掉电不丢失。
- **报警指示**：正常状态 LED 常亮，报警时 LED 闪烁、蜂鸣器间歇短鸣；静音后关闭声音。
- **单按键交互**：短按切换屏幕 / 调整设置项，长按移动设置行或快速切换静音。
- **串口遥测**：每 200 ms 输出一行 JSON，Python 监控脚本解析后可落地为 CSV（标准库 + pyserial）。

## 硬件接线（esp32dev）

| 功能 | 模块引脚 | ESP32 引脚 |
| --- | --- | --- |
| I2C 数据（ADXL345 + OLED 共用） | SDA | GPIO 21 |
| I2C 时钟（ADXL345 + OLED 共用） | SCL | GPIO 22 |
| ADXL345 地址 | — | 0x53 |
| OLED 地址 | — | 0x3C |
| 状态 LED | LED | GPIO 2 |
| 有源蜂鸣器 | Buzzer | GPIO 25 |
| 按键（内部上拉，按下接 GND） | Button | GPIO 27 |

> ADXL345 与 OLED 的 VCC 接 3.3 V，GND 共地；按键无需外接上拉电阻。
> 引脚、阈值上下限与采样周期均在 `include/config.h` 中修改。

## 按键操作

| 操作 | 非设置屏幕 | 设置屏幕 |
| --- | --- | --- |
| 短按 | 切换屏幕：振动 → 倾角 → 设置 | 调整当前选中行并返回振动屏幕 |
| 长按 | 快速切换静音 / 取消静音 | 选择下一行（振动阈值 → 倾角阈值 → 静音） |

设置行说明：

- `VIB 0.25G`：振动 RMS 报警阈值，每次加 0.05 g，到上限后回到下限。
- `TILT 15.0D`：倾角报警阈值，每次加 1°，到上限后回到下限。
- `MUTE ON/OFF`：蜂鸣器静音开关。

## 目录结构

```
VibeDesk/
├── include/
│   ├── config.h            # 引脚、地址、默认阈值、NVS 键与时序配置
│   ├── adxl345.h           # ADXL345 I2C 驱动
│   ├── motion_metrics.h    # 振动 RMS 与倾角计算
│   ├── alarm_settings.h    # NVS 持久化阈值与静音开关
│   ├── led_indicator.h     # 状态 LED 指示
│   ├── buzzer.h            # 非阻塞蜂鸣器报警
│   ├── button_input.h       # 防抖按键与短按 / 长按事件
│   ├── oled_display.h       # 自绘 SSD1306 面板驱动（无第三方图形库）
│   └── panel_view.h         # 屏幕状态机与各界面渲染
├── src/
│   ├── main.cpp
│   ├── adxl345.cpp
│   ├── motion_metrics.cpp
│   ├── alarm_settings.cpp
│   ├── led_indicator.cpp
│   ├── buzzer.cpp
│   ├── button_input.cpp
│   ├── oled_display.cpp
│   └── panel_view.cpp
├── tools/
│   ├── vibedesk_monitor.py  # 串口 JSON 监控 → CSV 记录脚本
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

固件不依赖第三方 Arduino 库；ADXL345 与 OLED 均通过原始 I2C 寄存器驱动。

## Python 监控工具

```bash
pip install -r tools/requirements.txt
python3 tools/vibedesk_monitor.py --port /dev/ttyUSB0
python3 tools/vibedesk_monitor.py --port /dev/ttyUSB0 --log vibedesk.csv
```

## 串口 JSON 示例

```json
{
  "uptime_ms": 12480,
  "rms_g": 0.12,
  "tilt_deg": 8.20,
  "roll_deg": 3.15,
  "pitch_deg": 7.52,
  "vib_thr": 0.25,
  "tilt_thr": 15.0,
  "alarm": false,
  "muted": false,
  "fault": false
}
```

## 说明

- 本工程为 AI 从零原创实现，未搬运现成开源仓库源码。
- 工程内不包含任何 Wi-Fi、MQTT 或网络相关模块；`.pio/` 构建缓存不提交到仓库。
