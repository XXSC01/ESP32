#pragma once

#include <Arduino.h>

#include "config.h"

enum class FanMode : uint8_t {
    Off = 0,
    Manual = 1,
    Auto = 2
};

// Fan duty model and closed-loop thermal regulation.
//
// Off:    PWM duty forced to 0.
// Manual: PWM duty follows the user-set percentage directly.
// Auto:   hysteretic thermal control. When the temperature is at/above
//         target + hysteresis the demanded duty rises proportionally with
//         the error (minimum run duty while cooling); when it drops to
//         target - hysteresis the fan ramps down to 0. Between the two
//         thresholds the last demanded duty is held.
//
// Duty changes are slew-limited so the fan never jumps abruptly. The selected
// mode, manual duty and target temperature are persisted in NVS.
class FanController {
public:
    void begin();

    // Advance the control law. tempValid=false means the NTC reading is bad;
    // in Auto mode the fan is failed-safe to full speed.
    void update(float temperatureC, bool tempValid, uint32_t nowMs);

    void setMode(FanMode mode);
    void setManualDuty(uint8_t percent);
    void setTargetTemp(float celsius);

    FanMode mode() const { return mode_; }
    uint8_t dutyPercent() const { return currentDuty_; }
    uint8_t manualDuty() const { return manualDuty_; }
    float targetTemp() const { return targetTempC_; }
    bool cooling() const { return cooling_; }
    bool sensorFault() const { return sensorFault_; }

    static const char* modeName(FanMode mode);
    const char* modeName() const { return modeName(mode_); }

private:
    FanMode mode_ = FanMode::Off;
    uint8_t manualDuty_ = 40;
    uint8_t currentDuty_ = 0;
    float targetTempC_ = FP_TARGET_TEMP_C;
    float autoDesired_ = 0.0f;
    bool cooling_ = false;
    bool sensorFault_ = false;
    uint32_t lastUpdateMs_ = 0;

    void applyPwm(uint8_t percent);
    void loadSettings();
    void persistSettings();
    static uint8_t clampPercent(int value);
};
