#pragma once

#include <Arduino.h>

// HC-SR04 超声波测距驱动：触发脉冲 -> 测量 echo 高电平宽度 -> 换算距离（cm）。
// 回波超时、近距盲区或超量程时返回 false，并由上层标记故障。
class UltrasonicSensor {
public:
    UltrasonicSensor(int trigPin, int echoPin);

    void begin();

    // 读取一次距离。成功时写入 cm 并返回 true；无效回波返回 false。
    bool readDistance(float &cm);

    bool lastValid() const { return _lastValid; }

private:
    int  _trig;
    int  _echo;
    bool _lastValid;
};
