#include "relay_channel.h"
#include "config.h"

static uint32_t clampDuration(uint32_t value) {
    if (value < MIN_DURATION_MS) return MIN_DURATION_MS;
    if (value > MAX_DURATION_MS) return MAX_DURATION_MS;
    return value;
}

void RelayChannel::begin(uint8_t pin, uint8_t index) {
    pin_ = pin;
    index_ = index;
    pinMode(pin_, OUTPUT);
    writeOutput(false);
    rt_ = ChannelRuntime{};
}

void RelayChannel::applyConfig(const ChannelConfig &cfg) {
    cfg_ = cfg;
    cfg_.onMs = clampDuration(cfg_.onMs);
    cfg_.offMs = clampDuration(cfg_.offMs);
    if (cfg_.cycleCount != CONTINUOUS_CYCLES) {
        cfg_.cycleCount = constrain(cfg_.cycleCount, MIN_CYCLES, MAX_CYCLES);
    }

    // Re-evaluate static modes immediately; timed modes keep their runtime.
    if (cfg_.mode == ChannelMode::Off) {
        stop();
    } else if (cfg_.mode == ChannelMode::On) {
        rt_.state = ChannelState::On;
        rt_.outputOn = true;
        writeOutput(true);
    } else {
        // Pulse/Single: start only when explicitly started or restored.
        if (!rt_.outputOn && rt_.state != ChannelState::On) {
            writeOutput(false);
        }
    }
}

void RelayChannel::writeOutput(bool on) {
    rt_.outputOn = on;
    bool level = on;
#if !RELAY_ACTIVE_HIGH
    level = !on;
#endif
    digitalWrite(pin_, level ? HIGH : LOW);
}

void RelayChannel::enterOnPhase(uint32_t now) {
    rt_.state = ChannelState::On;
    rt_.startedAt = now;
    rt_.phaseEndsAt = now + cfg_.onMs;
    writeOutput(true);
}

void RelayChannel::enterOffPhase(uint32_t now) {
    rt_.state = ChannelState::Off;
    rt_.phaseEndsAt = now + cfg_.offMs;
    writeOutput(false);
}

void RelayChannel::finish() {
    rt_.state = ChannelState::Done;
    rt_.phaseEndsAt = 0;
    writeOutput(false);
}

void RelayChannel::startCycle() {
    if (cfg_.mode != ChannelMode::Pulse && cfg_.mode != ChannelMode::Single) return;
    rt_.completedCycles = 0;
    rt_.state = ChannelState::Idle;
    enterOnPhase(millis());
}

void RelayChannel::triggerSingle() {
    ChannelConfig oneShot = cfg_;
    oneShot.mode = ChannelMode::Single;
    oneShot.cycleCount = 1;
    applyConfig(oneShot);
    rt_.completedCycles = 0;
    enterOnPhase(millis());
}

void RelayChannel::stop() {
    rt_.state = ChannelState::Idle;
    rt_.phaseEndsAt = 0;
    rt_.completedCycles = 0;
    writeOutput(false);
}

void RelayChannel::setOutput(bool on) {
    cfg_.mode = on ? ChannelMode::On : ChannelMode::Off;
    cfg_.enabled = true;
    rt_.state = on ? ChannelState::On : ChannelState::Idle;
    rt_.phaseEndsAt = 0;
    writeOutput(on);
}

void RelayChannel::update() {
    uint32_t now = millis();

    switch (cfg_.mode) {
        case ChannelMode::Off:
            if (rt_.outputOn) writeOutput(false);
            rt_.state = ChannelState::Idle;
            return;
        case ChannelMode::On:
            if (!rt_.outputOn) writeOutput(true);
            rt_.state = ChannelState::On;
            return;
        case ChannelMode::Single:
        case ChannelMode::Pulse:
            break;
    }

    if (rt_.state != ChannelState::On && rt_.state != ChannelState::Off) return;
    if (int32_t(now - rt_.phaseEndsAt) < 0) return;

    if (rt_.state == ChannelState::On) {
        rt_.completedCycles++;
        if (cfg_.mode == ChannelMode::Single ||
            (cfg_.cycleCount != CONTINUOUS_CYCLES && rt_.completedCycles >= cfg_.cycleCount)) {
            finish();
            return;
        }
        enterOffPhase(now);
    } else {
        enterOnPhase(now);
    }
}

uint32_t RelayChannel::remainingMs() const {
    if (rt_.state != ChannelState::On && rt_.state != ChannelState::Off) return 0;
    int32_t left = int32_t(rt_.phaseEndsAt - millis());
    return left > 0 ? uint32_t(left) : 0;
}

void RelayChannel::restoreRuntime(const ChannelRuntime &rt) {
    rt_ = rt;
    writeOutput(rt_.outputOn);
}

ChannelRuntime RelayChannel::runtime() const {
    return rt_;
}
