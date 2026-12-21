#pragma once
#include <Arduino.h>

// Presence state of the workstation terminal.
enum class TallyState : uint8_t {
    Available = 0,
    Busy      = 1,
    Away      = 2,
    Offline   = 3
};

// Owns the presence state, the button-press counter and the last-change
// timestamp. Network and UI layers read it; they do not mutate it directly.
class TallyModel {
public:
    TallyState state = TallyState::Available;
    uint32_t presses = 0;
    uint32_t lastChangeMs = 0;

    void begin();
    TallyState next() const;
    void cycle();
    bool setState(const String& name);          // returns false on unknown name
    const char* label() const;
    const char* symbol() const;                // machine state name
    static const char* symbolOf(TallyState s);
    static bool nameToState(const String& name, TallyState& out);
    String toJsonPayload(const String& device, const String& ip, int rssi) const;
};
