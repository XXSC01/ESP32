#pragma once
#include <Arduino.h>

// Persisted terminal settings kept in the ESP32 NVS (Preferences):
// mute switch, device display name and the last issued sequence number.
class BellSettings {
public:
    void     begin();
    bool     muted() const;
    void     setMuted(bool muted);
    const String& deviceName() const;
    uint32_t lastSeq() const;
    void     saveSeq(uint32_t seq);

private:
    bool     muted_ = false;
    String   name_;
    uint32_t lastSeq_ = 0;
};
