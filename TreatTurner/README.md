# TreatTurner

TreatTurner 是一个原创的 ESP32 舵机出料闸/零食轮外设：按一下实体按键，舵机从复位角度转到出料角度，停留片刻后自动回位；串口监控脚本可以查看状态、调整角度、清零次数并远程触发出料。

它适合做桌面宠物零食机、小颗粒物料分发器或舵机闸门原型。工程不依赖第三方 Arduino 库，舵机 PWM 使用 ESP32 LEDC，角度和计数保存在 NVS。

## 功能

- 单按键触发：短按执行一次“打开—停留—回位”流程。
- 舵机角度可校准：复位角和出料角通过串口设置并掉电保存。
- 出料计数：每次接受出料请求后计数加一，可远程清零。
- 状态遥测：每秒输出一行 JSON，包含状态、当前角度、计数和已保存角度。
- Python 监控：实时显示状态、记录 CSV，并支持交互式下发命令。
- 忙时保护：出料流程未结束时，按键和串口出料请求会被拒绝，避免重复动作。
- 板载 LED 指示：空闲慢闪，动作期间常亮。

## 硬件

默认接线：

- 舵机信号线：GPIO14
- 按键：GPIO27，另一端接 GND；固件使用内部上拉，低电平有效
- LED：GPIO2，串联限流电阻后接 GND
- 舵机电源：建议使用独立 5V 电源，不建议长期直接从 ESP32 USB 口取电
- 舵机电源地与 ESP32 GND 必须共地

机械结构需要根据实际舵机和零食颗粒调整。推荐使用一个可转动的拨片、闸门或小料轮：复位时挡住出料口，转到出料角时让一份颗粒落下，随后回位。若舵机行程不足以带动结构，可把出料角设置为与复位角相差 30°～60°，并先空载测试。

## 串口命令

波特率为 115200，命令以换行结束。

- `PING`：通信检查。
- `DISPENSE` 或 `FEED`：触发出料。
- `STATUS`：立即输出一次 JSON 状态。
- `HOME <角度>`：设置复位角度，范围 5～175。
- `OPEN <角度>`：设置出料角度，范围 5～175。
- `ANGLES <复位角> <出料角>`：同时设置两个角度。
- `COUNT RESET`：清零出料计数。
- `HELP`：显示命令列表。

示例：

```text
HOME 12
OPEN 78
ANGLES 10 82
DISPENSE
STATUS
```

角度会写入 NVS；设备重启后继续使用上次保存的值。若机械安装方向相反，可交换两个角度，或把舵机安装位置反向固定。

## Python 监控

安装依赖：

```bash
pip install -r tools/requirements.txt
```

运行监控：

```bash
python3 tools/treatturner_monitor.py --port /dev/ttyUSB0
```

Windows 下通常使用 `COM3` 等端口：

```powershell
python3 tools/treatturner_monitor.py --port COM3
```

连接后立即触发一次：

```bash
python3 tools/treatturner_monitor.py --port /dev/ttyUSB0 --dispense
```

监控脚本会把 JSON 遥测追加到 `treatturner.csv`。交互模式下可直接输入 `dispense`、`status`、`home 12`、`open 78`、`count reset` 等命令。

## 编译与烧录

使用 PlatformIO：

```bash
pio run
pio run --target upload
pio device monitor
```

也可以在 PlatformIO IDE 中选择 `esp32dev` 环境执行 Build/Upload。

## 源码结构

- `include/config.h`：引脚、时序、角度范围和 NVS 键名。
- `include/servo_driver.h` / `src/servo_driver.cpp`：LEDC PWM 与非阻塞角度运动。
- `include/treat_controller.h` / `src/treat_controller.cpp`：出料状态机、计数和角度校验。
- `include/device_settings.h` / `src/device_settings.cpp`：NVS 持久化。
- `include/button_input.h` / `src/button_input.cpp`：消抖按键。
- `include/serial_link.h` / `src/serial_link.cpp`：串口命令和 JSON 遥测。
- `src/main.cpp`：命令解析、按键、LED 和主循环。
- `tools/treatturner_monitor.py`：Python 监控/命令工具。

## 验证说明

本工程在云端执行 PlatformIO 编译检查。没有连接真实舵机、按键和电源时，编译通过不代表机械动作、负载能力或实际出料量已经验证；首次上板请先断开机械负载，确认舵机方向、限位和供电后再安装料斗。
