#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include <Arduino.h>

class UltrasonicSensor {
public:
    void begin();
    // Non-blocking distance update. Returns last valid distance in cm;
    // negative means no valid reading yet.
    float readDistanceCm();
    bool obstacleDetected() const { return obstacle_; }

private:
    unsigned long lastTrigger_ = 0;
    unsigned long pulseStart_ = 0;
    bool waitingEcho_ = false;
    float lastDistanceCm_ = -1.0f;
    uint8_t closeSamples_ = 0;
    bool obstacle_ = false;
};

#endif // ULTRASONIC_H
