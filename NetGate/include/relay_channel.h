#pragma once

#include <Arduino.h>

// One relay output channel. The channel keeps its own on/off state and an
// optional auto-off countdown; update() runs the countdown without blocking
// the main loop.
class RelayChannel {
public:
    void begin(uint8_t pin, bool activeLow, uint8_t index);

    // Switch the channel on or off. When timedSeconds > 0 the channel switches
    // off automatically after the given number of seconds; 0 means stay on
    // until switched off explicitly.
    void setOn(bool on, uint32_t timedSeconds = 0);
    void toggle();
    void update();

    // Restore a persisted on/off state without applying a fresh timer.
    void restore(bool on);

    bool isOn() const { return on_; }
    uint8_t index() const { return index_; }
    uint32_t remainingMs() const;

private:
    void applyOutput() const;

    uint8_t pin_ = 0;
    uint8_t index_ = 0;
    bool activeLow_ = true;
    bool on_ = false;
    uint32_t timerEndMs_ = 0;
};
