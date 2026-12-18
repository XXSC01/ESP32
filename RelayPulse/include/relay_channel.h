#ifndef RELAY_CHANNEL_H
#define RELAY_CHANNEL_H

#include <Arduino.h>
#include "config.h"

enum class ChannelMode : uint8_t {
    Off = 0,       // always relay off
    On = 1,        // always relay on
    Pulse = 2,     // timed on/off cycle, repeat cycleCount times (0 = forever)
    Single = 3     // one on pulse, then return to off
};

enum class ChannelState : uint8_t {
    Idle = 0,
    On = 1,
    Off = 2,
    Done = 3
};

struct ChannelConfig {
    ChannelMode mode = ChannelMode::Off;
    uint32_t onMs = 1000;
    uint32_t offMs = 1000;
    uint32_t cycleCount = CONTINUOUS_CYCLES; // 0 = continuous
    bool enabled = false;
};

struct ChannelRuntime {
    ChannelState state = ChannelState::Idle;
    uint32_t startedAt = 0;
    uint32_t phaseEndsAt = 0;
    uint32_t completedCycles = 0;
    bool outputOn = false;
};

class RelayChannel {
public:
    void begin(uint8_t pin, uint8_t index);
    void update();

    void applyConfig(const ChannelConfig &cfg);
    const ChannelConfig &config() const { return cfg_; }
    ChannelConfig &config() { return cfg_; }

    // Web/button actions.
    void startCycle();
    void triggerSingle();
    void stop();
    void setOutput(bool on);

    bool outputOn() const { return rt_.outputOn; }
    ChannelState state() const { return rt_.state; }
    uint32_t completedCycles() const { return rt_.completedCycles; }
    uint32_t remainingMs() const;

    void restoreRuntime(const ChannelRuntime &rt);
    ChannelRuntime runtime() const;

private:
    uint8_t pin_ = 0;
    uint8_t index_ = 0;
    ChannelConfig cfg_;
    ChannelRuntime rt_;

    void writeOutput(bool on);
    void enterOnPhase(uint32_t now);
    void enterOffPhase(uint32_t now);
    void finish();
};

#endif // RELAY_CHANNEL_H
