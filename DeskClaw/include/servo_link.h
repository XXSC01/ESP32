#pragma once

#include <Arduino.h>

// ServoLink drives the two servos through the ESP32 LEDC peripheral. No
// external servo library is used: angle in degrees is converted to a pulse
// width in microseconds and then to a LEDC duty value.
class ServoLink {
public:
    bool begin();
    void writeGrip(int angle);
    void writeWrist(int angle);

private:
    bool ready_ = false;
    static uint32_t angleToDuty(int angle);
};
