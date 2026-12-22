#pragma once
#include <Arduino.h>

// Persisted alarm thresholds and mute switch. Backed by the Arduino-ESP32
// Preferences NVS so values survive a power cycle without any network setup.
class AlarmSettings {
public:
    bool begin();

    float vibThresholdG() const { return vibThresholdG_; }
    float tiltThresholdDeg() const { return tiltThresholdDeg_; }
    bool muted() const { return muted_; }

    void setVibThresholdG(float value);
    void setTiltThresholdDeg(float value);
    void toggleMuted();
    void save();

private:
    float vibThresholdG_ = 0.0F;
    float tiltThresholdDeg_ = 0.0F;
    bool  muted_ = false;
};
