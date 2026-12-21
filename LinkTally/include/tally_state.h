#pragma once
#include <Arduino.h>

enum class TallyState : uint8_t {
    Available = 0,
    Busy      = 1,
    Away      = 2,
    Offline   = 3
};

class TallyModel {
public:
    TallyState state = TallyState::Available;
    uint32_t presses = 0;
    uint32_t lastChangeMs = 0;

    void begin();
    TallyState next() const;
    void cycle();
    bool setState(const String& name);
    const char* label() const;
    const char* symbol() const;
    static const char* symbolOf(TallyState s);
    static bool nameToState(const String& name, TallyState& out);
    String toJsonPayload(const String& device, const String& ip, int rssi) const;
};
