#include "ultrasonic_sensor.h"
#include "config.h"

UltrasonicSensor::UltrasonicSensor(int trigPin, int echoPin)
    : _trig(trigPin), _echo(echoPin), _lastValid(false) {}

void UltrasonicSensor::begin() {
    pinMode(_trig, OUTPUT);
    pinMode(_echo, INPUT);
    digitalWrite(_trig, LOW);
}

bool UltrasonicSensor::readDistance(float &cm) {
    // 发送 10 µs 触发脉冲
    digitalWrite(_trig, LOW);
    delayMicroseconds(2);
    digitalWrite(_trig, HIGH);
    delayMicroseconds(10);
    digitalWrite(_trig, LOW);

    const uint32_t timeout = ULTRASONIC_TIMEOUT_US;
    uint32_t now = micros();

    // 等待 echo 上升沿
    while (digitalRead(_echo) == LOW) {
        if (micros() - now > timeout) {
            _lastValid = false;
            return false;
        }
    }
    uint32_t rise = micros();

    // 等待 echo 下降沿，测量高电平宽度
    while (digitalRead(_echo) == HIGH) {
        if (micros() - rise > timeout) {
            _lastValid = false;
            return false;
        }
    }
    uint32_t pulseUs = micros() - rise;

    // 声速 343 m/s：距离(cm) = 脉宽(µs) * 343 / 2 / 10000 ≈ 脉宽 * 0.01715
    float distance = pulseUs * 0.01715f;

    if (distance < MIN_VALID_CM || distance > MAX_VALID_CM) {
        _lastValid = false;
        return false;
    }

    cm = distance;
    _lastValid = true;
    return true;
}
