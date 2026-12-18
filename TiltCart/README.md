# TiltCart

ESP32 离线两轮差速小车：MPU6050 姿态控制 + HC-SR04 超声波避障 + OLED 状态显示。不连接 Wi-Fi，不提供局域网或公网控制。

## 功能

- **校准待机模式**：电机关闭，采集平放状态下的 IMU 零偏。
- **姿态手动模式**：前倾/后仰/左倾/右倾映射为前进、后退、左转、右转；放平后停车。
- **巡航避障模式**：低速直行；检测到近距离障碍后刹车并在固定窗口内转向，随后恢复巡航。
- 安全层：紧急制动按键、IMU 异常停车、最大电机占空比限制、非阻塞超声波测距。
- 串口输出 CSV 遥测，Python 工具可记录到本地 CSV。

## 工程结构

```
TiltCart/
├── platformio.ini
├── README.md
├── include/
│   ├── config.h              # 引脚、占空比、角度阈值、避障参数
│   ├── motor_driver.h        # 左右电机 PWM/方向抽象
│   ├── motion_controller.h   # 差速解算、模式决策
│   ├── imu_holder.h           # MPU6050 读取与零偏校准
│   ├── ultrasonic.h           # 非阻塞超声波测距
│   ├── button_input.h         # 按键消抖
│   ├── display_ui.h           # OLED 刷新接口
│   └── safety_monitor.h       # 刹车、故障与状态汇总
├── src/
│   ├── main.cpp
│   ├── motor_driver.cpp
│   ├── motion_controller.cpp
│   ├── imu_holder.cpp
│   ├── ultrasonic.cpp
│   ├── button_input.cpp
│   ├── display_ui.cpp
│   └── safety_monitor.cpp
└── tools/
    ├── cart_telemetry.py      # 串口遥测与可选 CSV 日志
    └── requirements.txt
```

## 接线

| ESP32 引脚 | 外设 | 说明 |
|---|---|---|
| GPIO25 | 左电机 AIN1 | 左轮方向信号 1 |
| GPIO26 | 左电机 AIN2 | 左轮方向信号 2 |
| GPIO32 | 右电机 BIN1 | 右轮方向信号 1 |
| GPIO33 | 右电机 BIN2 | 右轮方向信号 2 |
| GPIO14 | HC-SR04 TRIG | 超声波触发 |
| GPIO12 | HC-SR04 ECHO | 回声；5V 模块需分压到 3.3V |
| GPIO21 | MPU6050 / OLED SDA | I2C 数据线，两模块共用总线 |
| GPIO22 | MPU6050 / OLED SCL | I2C 时钟线 |
| GPIO4 | 模式切换按键 | 另一端接 GND，内部上拉 |
| GPIO5 | 校准按键 | 另一端接 GND |
| GPIO18 | 紧急制动按键 | 另一端接 GND |
| GPIO13 | 有源蜂鸣器 | 障碍/故障提示 |

> 电机驱动 VM 使用独立电池供电；驱动板 GND 必须与 ESP32 GND 共地。电机电源不要从 ESP32 3.3V 引脚取电。

## 编译与烧录

```bash
pio run
pio run -t upload
pio device monitor
```

串口遥测格式：`mode,pitch,roll,distance_cm,left_speed,right_speed,fault`。

## 调试步骤

1. 先架空车轮，确认左右电机正反转方向；必要时交换电机接线或调整方向标志。
2. 车体水平放置，进入校准模式保存 IMU 零偏。
3. 在开阔场地低速测试姿态手动模式；再切换巡航避障模式观察刹车与转向。
4. 电池低压、传感器掉线或制动按键触发时，固件应停止电机输出。

## 安全边界

- 固件只控制本地电机、传感器和提示器件，不实现提权、签名绕过或其他系统破解功能。
- 电机负载按电压、电流和减速比单独选型；感性负载需按驱动模块要求配置续流保护。
- 首次上电前断开车轮负载，确认方向、限位和制动逻辑无误后再落地测试。
