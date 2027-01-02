#include "servo_driver.h"

#include <math.h>

#include "config.h"

ServoDriver::ServoDriver(int pin, float speedDegPerSec)
    : _pin(pin),
      _speedDegPerSec(speedDegPerSec),
      _currentAngle(treatturner::DEFAULT_HOME_ANGLE_DEG),
      _targetAngle(treatturner::DEFAULT_HOME_ANGLE_DEG),
      _lastUpdateMs(0),
      _attached(false) {}

void ServoDriver::begin() {
    _attached = ledcAttach(
        _pin, treatturner::SERVO_FREQUENCY_HZ,
        treatturner::SERVO_RESOLUTION_BITS);
    _lastUpdateMs = millis();
    writeAngle(_currentAngle);
}

void ServoDriver::setAngle(float angle) {
    _currentAngle = angle;
    _targetAngle = angle;
    _lastUpdateMs = millis();
    writeAngle(angle);
}

void ServoDriver::moveTo(float targetAngle, uint32_t now) {
    _targetAngle = targetAngle;
    _lastUpdateMs = now;
}

void ServoDriver::update(uint32_t now) {
    if (!moving()) {
        return;
    }

    const float dtSec = static_cast<float>(now - _lastUpdateMs) / 1000.0f;
    _lastUpdateMs = now;

    if (dtSec <= 0.0f) {
        return;
    }

    const float delta = _targetAngle - _currentAngle;
    const float maxStep = _speedDegPerSec * dtSec;

    if (fabsf(delta) <= maxStep) {
        _currentAngle = _targetAngle;
    } else {
        _currentAngle += (delta > 0.0f ? maxStep : -maxStep);
    }

    writeAngle(_currentAngle);
}

bool ServoDriver::moving() const {
    return fabsf(_targetAngle - _currentAngle) > 0.05f;
}

float ServoDriver::currentAngle() const {
    return _currentAngle;
}

float ServoDriver::targetAngle() const {
    return _targetAngle;
}

float ServoDriver::angleToDuty(float angle) const {
    const float clamped = constrain(
        angle, treatturner::MIN_ANGLE_DEG, treatturner::MAX_ANGLE_DEG);
    const float pulseUs =
        treatturner::SERVO_MIN_PULSE_US +
        (clamped / 180.0f) *
            (treatturner::SERVO_MAX_PULSE_US -
             treatturner::SERVO_MIN_PULSE_US);
    const float dutyRatio = pulseUs / treatturner::SERVO_PERIOD_US;
    return dutyRatio * static_cast<float>((1U << treatturner::SERVO_RESOLUTION_BITS) - 1);
}

void ServoDriver::writeAngle(float angle) {
    if (!_attached) {
        return;
    }
    ledcWrite(_pin, static_cast<uint32_t>(angleToDuty(angle)));
}
