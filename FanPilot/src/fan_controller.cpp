#include "fan_controller.h"
#include "config.h"

#include <Preferences.h>

void FanController::begin() {
    loadSettings();

    // Arduino-ESP32 3.x/4.x LEDC API.
    ledcAttach(FP_PIN_FAN_PWM, FP_PWM_FREQ_HZ, FP_PWM_RES_BITS);
    applyPwm(currentDuty_);
}

uint8_t FanController::clampPercent(int value) {
    if (value < 0) return 0;
    if (value > 100) return 100;
    return static_cast<uint8_t>(value);
}

void FanController::applyPwm(uint8_t percent) {
    const uint32_t duty =
        static_cast<uint32_t>(roundf(static_cast<float>(percent) / 100.0f *
                                     FP_PWM_MAX_DUTY));
    ledcWrite(FP_PIN_FAN_PWM, duty);
}

void FanController::loadSettings() {
    Preferences prefs;
    prefs.begin(FP_NVS_NAMESPACE, true);  // read-only

    const uint8_t savedMode =
        prefs.getUChar(FP_NVS_MODE_KEY, static_cast<uint8_t>(FanMode::Off));
    if (savedMode <= static_cast<uint8_t>(FanMode::Auto)) {
        mode_ = static_cast<FanMode>(savedMode);
    }

    manualDuty_ = clampPercent(
        static_cast<int>(prefs.getUChar(FP_NVS_DUTY_KEY, 40)));

    const float savedTarget =
        prefs.getFloat(FP_NVS_TEMP_KEY, FP_TARGET_TEMP_C);
    if (savedTarget >= 10.0f && savedTarget <= 45.0f) {
        targetTempC_ = savedTarget;
    }
    prefs.end();

    // Start from the persisted manual value; in Auto the first update computes
    // the demand. Off keeps the output at zero until a mode change.
    currentDuty_ = (mode_ == FanMode::Off) ? 0 : manualDuty_;
    autoDesired_ = static_cast<float>(currentDuty_);
}

void FanController::persistSettings() {
    Preferences prefs;
    prefs.begin(FP_NVS_NAMESPACE, false);
    prefs.putUChar(FP_NVS_MODE_KEY, static_cast<uint8_t>(mode_));
    prefs.putUChar(FP_NVS_DUTY_KEY, manualDuty_);
    prefs.putFloat(FP_NVS_TEMP_KEY, targetTempC_);
    prefs.end();
}

void FanController::setMode(FanMode mode) {
    if (mode == mode_) {
        return;
    }
    mode_ = mode;
    if (mode == FanMode::Auto) {
        // Avoid a jump from the previous output while the hysteresis band is
        // active; the first computed demand will ramp from current duty.
        autoDesired_ = static_cast<float>(currentDuty_);
        cooling_ = false;
    }
    persistSettings();
}

void FanController::setManualDuty(uint8_t percent) {
    manualDuty_ = clampPercent(percent);
    persistSettings();
}

void FanController::setTargetTemp(float celsius) {
    if (celsius < 10.0f || celsius > 45.0f) {
        return;
    }
    targetTempC_ = celsius;
    persistSettings();
}

void FanController::update(float temperatureC, bool tempValid, uint32_t nowMs) {
    float dtSeconds = 0.0f;
    if (lastUpdateMs_ != 0) {
        dtSeconds = static_cast<float>(nowMs - lastUpdateMs_) / 1000.0f;
    }
    lastUpdateMs_ = nowMs;
    // Guard against a huge gap after a stall / watchdog.
    if (dtSeconds > 0.25f) {
        dtSeconds = 0.25f;
    }

    float desired = 0.0f;
    sensorFault_ = false;

    if (mode_ == FanMode::Off) {
        desired = 0.0f;
        cooling_ = false;
    } else if (mode_ == FanMode::Manual) {
        desired = static_cast<float>(manualDuty_);
        cooling_ = manualDuty_ > 0;
    } else {  // Auto
        if (!tempValid) {
            // Fail safe: run at full speed when the temperature source is bad.
            sensorFault_ = true;
            cooling_ = true;
            desired = static_cast<float>(FP_MAX_DUTY);
        } else {
            const float highThreshold = targetTempC_ + FP_HYSTESIS_C;
            const float lowThreshold = targetTempC_ - FP_HYSTESIS_C;

            if (temperatureC >= highThreshold) {
                cooling_ = true;
                float over =
                    (temperatureC - highThreshold) / FP_FULL_BAND_C;
                if (over < 0.0f) over = 0.0f;
                if (over > 1.0f) over = 1.0f;
                desired = static_cast<float>(FP_MIN_RUN_DUTY) +
                          over * static_cast<float>(FP_MAX_DUTY - FP_MIN_RUN_DUTY);
            } else if (temperatureC <= lowThreshold) {
                cooling_ = false;
                desired = 0.0f;
            } else {
                // Inside the hysteresis band: hold the last demanded duty.
                desired = autoDesired_;
            }
        }
    }

    autoDesired_ = desired;

    // Slew-rate limit the actual output.
    const float maxStep = FP_SLEW_PER_SEC * dtSeconds;
    float current = static_cast<float>(currentDuty_);
    if (desired > current) {
        current = (desired - current <= maxStep) ? desired : current + maxStep;
    } else if (desired < current) {
        current = (current - desired <= maxStep) ? desired : current - maxStep;
    }
    if (current < 0.0f) current = 0.0f;
    if (current > 100.0f) current = 100.0f;
    currentDuty_ = static_cast<uint8_t>(current + 0.5f);

    applyPwm(currentDuty_);
}

const char* FanController::modeName(FanMode mode) {
    switch (mode) {
        case FanMode::Manual: return "manual";
        case FanMode::Auto:   return "auto";
        case FanMode::Off:
        default:              return "off";
    }
}
