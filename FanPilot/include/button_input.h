#pragma once

#include <Arduino.h>

enum class ButtonEvent {
    None,
    ShortPress,
    LongPress
};

// Debounced active-low button. A press released before the long-press
// threshold is a short press; holding past the threshold fires a long press
// once (repeat events are not emitted while held).
class ButtonInput {
public:
    void begin();
    void update();
    ButtonEvent consume();

private:
    int lastRaw_ = HIGH;
    int stableLevel_ = HIGH;
    uint32_t debounceSinceMs_ = 0;
    uint32_t pressStartMs_ = 0;
    bool longFired_ = false;
    ButtonEvent pending_ = ButtonEvent::None;
};
