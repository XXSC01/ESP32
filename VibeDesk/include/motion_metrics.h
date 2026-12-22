#pragma once
#include <Arduino.h>
#include "config.h"

// Derived motion metrics from the accelerometer samples:
//  - vibration RMS of the gravity-subtracted residual over a short window
//  - roll / pitch angles and the combined tilt magnitude in degrees
class MotionMetrics {
public:
    void begin();
    void update(float ax, float ay, float az);

    float vibrationRms() const { return vibRms_; }
    float tiltDeg() const { return tiltDeg_; }
    float rollDeg() const { return rollDeg_; }
    float pitchDeg() const { return pitchDeg_; }

private:
    float baseX_ = 0.0F;
    float baseY_ = 0.0F;
    float baseZ_ = 0.0F;
    float window_[VB_SAMPLE_WINDOW];
    int   windowIndex_ = 0;
    int   windowCount_ = 0;
    float vibRms_ = 0.0F;
    float tiltDeg_ = 0.0F;
    float rollDeg_ = 0.0F;
    float pitchDeg_ = 0.0F;
};
