# ParcelScale

基于 **HX711 24 位称重 ADC** 与 **SSD1306 128×64 OLED** 的桌面包裹秤：实时显示重量、稳定状态与过载提示，支持按键去皮、g/kg 切换、串口标定与 Python 监控落盘。

本工程为 AI 从零设计的原创实现，不包含任何现成公开仓库的源码；HX711 位拨时序与 SSD1306 初始化序列依据器件手册自行编写，仅依赖 Arduino-ESP32 核心（无第三方库）。

## 功能

- HX711 通道 A、增益 128 读取，内部关中断时钟采样，减少抖动。
- 按键短按**去皮（Tare）**，长按在 **g / kg** 之间切换。
- 滑动平均 + 滑窗极差稳定判定，重量稳定后才锁定显示值。
- 过载阈值（默认 5 kg）LED 快闪 + 屏幕 `OVERLOAD` 提示。
- 标定系数与去皮零点通过 NVS（`Preferences`）断电保存。
- 串口输出 JSON 遥测，Python 脚本实时显示并记录 CSV；支持下行命令。
- 无 OLED 时自动降级为纯串口运行，不影响称重与标定。

## 硬件清单

| 器件 | 说明 |
| --- | --- |
| ESP32 开发板（esp32dev） | Arduino 框架 |
| HX711 称重模块 + 称重传感器（应变片/负载 cell） | 常见 5 kg 量程，按实际传感器修改阈值与标定 |
| SSD1306 128×64 I2C OLED | 地址 `0x3C` |
| 轻触按键 | 内部上拉，按下接 GND |
| LED（可选） | 状态指示，串 220 Ω 限流电阻 |
| 杜邦线 / 面包板 | 接线 |

## 接线

| ESP32 引脚 | 连接 | 说明 |
| --- | --- | --- |
| GPIO25 | HX711 `DT`（数据） | |
| GPIO26 | HX711 `SCK`（时钟） | |
| GPIO21 | OLED `SDA` | I2C 数据 |
| GPIO22 | OLED `SCL` | I2C 时钟 |
| GPIO27 | 按键一端 | 按键另一端接 GND（使用内部上拉） |
| GPIO2 | LED 正极（经电阻） | 负极接 GND；不接则仅无指示 |
| 3V3 / GND | HX711、OLED、LED 电源与地 | HX711 建议用稳定 3.3 V 供电 |

> 若使用的是 5 V 供电的 HX711 模块，注意其逻辑电平可能为 5 V；多数模块的 `DT/SCK` 与 ESP32 3.3 V 直连可工作，稳妥起见可串联限流或使用电平转换。称重传感器四线（E+、E-、S+、S-）按模块丝印接入，不要带电插拔。

引脚与阈值集中在 `include/config.h`，可按实际接线修改。

## 标定与去皮

首次使用需要标定，否则屏幕显示 `NO CAL` 与原始码 `RAW`。

1. 秤盘清空、保持静止，按一次按键或发送 `tare` 完成去皮。
2. 在秤盘上放置**已知质量**的标准砝码（例如 1000 g），等待读数稳定。
3. 通过串口发送 `cal 1000`（单位克），固件计算并保存每克对应的原始码增量。
4. 标定成功会回复 `ACK cal ok factor=...` 并保存到 NVS；之后断电重启仍有效。

标定要求载荷带来的原始码跨度大于 `MIN_CAL_SPAN_COUNTS`（默认 200），否则会拒绝以避免空秤误标定。更换传感器、改变安装或零点漂移较大时，建议重新去皮并标定。

## 构建与烧录

需要 [PlatformIO](https://platformio.org/)（含 Arduino-ESP32 平台）。

```bash
cd ParcelScale
pio run                 # 编译
pio run -t upload       # 编译并烧录（自动识别串口，也可 --upload-port /dev/ttyUSB0）
pio device monitor      # 串口监视，115200
```

`platformio.ini` 默认 `monitor_speed = 115200`。编译产物（`.pio/`、`*.bin`、`*.elf`、`build.log`）不纳入版本管理。

## 串口协议

上行每秒约 5 行 JSON：

```json
{"uptime_ms":12345,"raw":-120,"weight_g":1002.34,"smooth_g":1001.80,
 "calibrated":1,"stable":1,"overload":0,"sensor_ok":1,"unit":"g"}
```

未标定或传感器故障时 `weight_g/smooth_g` 为 `null`，并通过 `calibrated`、`sensor_ok` 指示。

下行文本命令（以换行结束，大小写不敏感）：

| 命令 | 作用 |
| --- | --- |
| `tare` | 以当前平均值去皮 |
| `cal <克>` | 用已知质量标定，如 `cal 1000` |
| `unit g` / `unit kg` | 切换显示与上报单位 |
| `reset` | 清除标定系数与去皮零点 |

## Python 监控工具

仅依赖 `pyserial`：

```bash
pip install -r tools/requirements.txt
python3 tools/parcelscale_monitor.py --port /dev/ttyUSB0 --out parcel.csv
# 连接后自动去皮 / 标定 / 设单位
python3 tools/parcelscale_monitor.py --port /dev/ttyUSB0 --tare --cal 1000
```

运行中可直接输入 `tare`、`cal 1000`、`unit kg`、`reset` 下发命令，`quit` 退出。CSV 字段与 JSON 一致。

## 屏幕状态

- `PARCEL SCALE` 标题与负载条；
- 大字号当前重量与单位；
- 底部状态：`STABLE`（稳定）、`MEASURING`（测量中）、`OVERLOAD`（过载）、`SEND CAL <G>`（未标定）、`HX711 FAIL`（采样超时）、`TARED/CAL OK/...`（短时操作反馈）。

LED：稳定常亮，测量中慢闪，过载快闪，传感器故障约 1 Hz 闪烁。

## 已知限制与改进方向

- 未做温度补偿与多点线性校准；高精度场合建议增加温度系数修正与两点/多点标定。
- 默认过载 5 kg、稳定阈值 3 g，需按实际传感器量程与机械结构调整。
- 标定系数为单斜率线性模型，未补偿秤盘偏心、蠕变与非线性。
- 本工程为离线本地串口方案，不含 Wi-Fi/云端上报；如需联网可在 `serial_telemetry` 基础上扩展。
- 未在无硬件环境下做板级验证；已完成源码级检查与 PlatformIO 编译（见提交说明中的编译状态）。

## 许可

沿用仓库根目录的 **MITNC-1.0（MIT + NO CLAUDE 双排除）** 许可，详见上级目录 `LICENSE`。
