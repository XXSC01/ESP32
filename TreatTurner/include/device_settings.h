#pragma once

#include <Arduino.h>

class DeviceSettings {
public:
    void begin();

    float homeAngle() const;
    float dispenseAngle() const;
    uint32_t dispenseCount() const;

    bool setAngles(float homeAngle, float dispenseAngle, String& error);
    void incrementCount();
    void resetCount();

private:
    float _homeAngle;
    float _dispenseAngle;
    uint32_t _dispenseCount;
};
