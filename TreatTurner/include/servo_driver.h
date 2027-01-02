#pragma once

#include <Arduino.h>

class ServoDriver {
public:
    explicit ServoDriver(int pin, float speedDegPerSec);

    void begin();
    void setAngle(float angle);
    void moveTo(float targetAngle, uint32_t now);
    void update(uint32_t now);

    bool moving() const;
    float currentAngle() const;
    float targetAngle() const;

private:
    int _pin;
    float _speedDegPerSec;
    float _currentAngle;
    float _targetAngle;
    uint32_t _lastUpdateMs;
    bool _attached;

    float angleToDuty(float angle) const;
    void writeAngle(float angle);
};
