#pragma once

#include <Arduino.h>

enum class ButtonId : uint8_t {
    Grip = 0,
    WristUp = 1,
    WristDown = 2,
    Count = 3
};

// ButtonPanel reads the three local pushbuttons with internal pull-ups and
// debounces each level. A consume(id) call reports one press edge that has
// been stable for the debounce window, then clears that flag.
class ButtonPanel {
public:
    void begin();
    void poll();
    bool consume(ButtonId id);

private:
    static constexpr uint8_t kCount = static_cast<uint8_t>(ButtonId::Count);

    bool pressed_[kCount] = {};
    bool stableLevel_[kCount] = {};
    uint32_t lastChangeMs_[kCount] = {};
    bool initialized_[kCount] = {};

    static uint8_t pinFor(ButtonId id);
};
