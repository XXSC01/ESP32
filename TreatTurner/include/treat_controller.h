#pragma once

#include <Arduino.h>

#include "device_settings.h"
#include "servo_driver.h"

enum class FeedState {
    Idle,
    Opening,
    Holding,
    Closing,
};

const char* feedStateName(FeedState state);

class TreatController {
public:
    TreatController(ServoDriver& servo, DeviceSettings& settings);

    void begin();
    void update(uint32_t now);

    bool requestDispense(uint32_t now);
    bool busy() const;
    FeedState state() const;
    float angle() const;
    uint32_t dispenseCount() const;

    bool setAngles(float homeAngle, float dispenseAngle, String& error);
    void resetCount();

private:
    ServoDriver& _servo;
    DeviceSettings& _settings;
    FeedState _state;
    uint32_t _stateStartedMs;

    void enterState(FeedState next, uint32_t now);
};
