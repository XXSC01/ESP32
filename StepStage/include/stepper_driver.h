#pragma once

#include <Arduino.h>

// ---------------------------------------------------------------------------
// StepperDriver: half-step driver for a 28BYJ-48 stepper through a ULN2003
// four-phase interface. The phase outputs are written directly with GPIO;
// no third-party motor library is used.
// ---------------------------------------------------------------------------

class StepperDriver {
public:
    void begin();

    // Advance one half-step toward increasing position.
    void stepForward();

    // Advance one half-step toward decreasing position.
    void stepBackward();

    // De-energize all four coils (releases the holding torque).
    void releaseCoils();

    uint8_t phase() const { return _phase; }

private:
    void writePhase(uint8_t phaseIndex);
    uint8_t _phase = 0;
};
