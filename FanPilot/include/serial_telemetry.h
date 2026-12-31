#pragma once

#include <Arduino.h>

class FanController;
class NtcSensor;
class Tachometer;
class FanNetwork;

// Emits one compact JSON status line over serial at a fixed interval so the
// Python monitor can parse it without a network connection.
class SerialTelemetry {
public:
    void begin();
    void update(uint32_t nowMs,
                const FanController& fan,
                const NtcSensor& sensor,
                const Tachometer& tach,
                const FanNetwork& network);

private:
    uint32_t lastEmitMs_ = 0;
};
