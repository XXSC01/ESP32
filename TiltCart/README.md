# TiltCart

ESP32 离线两轮差速姿态避障小车：MPU6050 读取俯仰/侧倾，HC-SR04 检测前方障碍，OLED 显示模式、姿态、距离和电机速度，蜂鸣器提示故障或障碍。不使用 Wi-Fi/LAN 控制。

## 模式

- **Calibration**：电机关闭，采集平放姿态零偏。
- **TiltManual**：车体前倾/后仰/左倾/右倾映射为前进、后退、左转、右转；放平停车。
- **CruiseAvoidance**：低速直行；检测到障碍后执行固定窗口转向，再恢复巡航。

## 硬件接线

| ESP32 GPIO | 外设 |
|---|---|
| GPIO25 | 左电机 AIN1 |
| GPIO26 | 左电机 AIN2 |
| GPIO32 | 右电机 BIN1 |
| GPIO33 | 右电机 BIN2 |
| GPIO14 | HC-SR04 TRIG |
| GPIO12 | HC-SR04 ECHO |
| GPIO21 | MPU6050/OLED SDA |
| GPIO22 | MPU6050/OLED SCL |
| GPIO4 | 模式按键 |
| GPIO5 | 校准按键 |
| GPIO18 | 紧急制动按键 |
| GPIO13 | 蜂鸣器 |

电机电源必须与 ESP32 共地；不要从 3.3V 引脚给电机供电。首次测试先架空车轮。

## 工程结构

```
TiltCart/
├── platformio.ini
├── README.md
├── include/
│   ├── config.h
│   ├── motor_driver.h
│   ├── motion_controller.h
│   ├── imu_holder.h
│   ├── ultrasonic.h
│   ├── button_input.h
│   ├── display_ui.h
│   └── safety_monitor.h
├── src/
│   ├── main.cpp
│   ├── motor_driver.cpp
│   ├── motion_controller.cpp
│   ├── imu_holder.cpp
│   ├── ultrasonic.cpp
│   ├── button_input.cpp
│   ├── display_ui.cpp
│   └── safety_monitor.cpp
└── tools/cart_telemetry.py
```

## 构建

PlatformIO：`pio run`；烧录：`pio run -t upload`；串口监视：`pio device monitor`。
