#include "stepper_driver.h"
#include "config.h"

// Half-step phase table; each row drives IN1, IN2, IN3, IN4 in order.
static const uint8_t PHASE_TABLE[8][4] = {
    {1, 0, 0, 0},
    {1, 1, 0, 0},
    {0, 1, 0, 0},
    {0, 1, 1, 0},
    {0, 0, 1, 0},
    {0, 0, 1, 1},
    {0, 0, 0, 1},
    {1, 0, 0, 1}
};

static const uint8_t PHASE_PINS[4] = {
    SS_PIN_IN1, SS_PIN_IN2, SS_PIN_IN3, SS_PIN_IN4
};

void StepperDriver::begin() {
    for (uint8_t i = 0; i < 4; ++i) {
        pinMode(PHASE_PINS[i], OUTPUT);
        digitalWrite(PHASE_PINS[i], LOW);
    }
    _phase = 0;
}

void StepperDriver::writePhase(uint8_t phaseIndex) {
    for (uint8_t i = 0; i < 4; ++i) {
        digitalWrite(PHASE_PINS[i], PHASE_TABLE[phaseIndex][i] ? HIGH : LOW);
    }
}

void StepperDriver::stepForward() {
    _phase = static_cast<uint8_t>((_phase + 1) % 8);
    writePhase(_phase);
}

void StepperDriver::stepBackward() {
    _phase = static_cast<uint8_t>((_phase + 7) % 8);
    writePhase(_phase);
}

void StepperDriver::releaseCoils() {
    for (uint8_t i = 0; i < 4; ++i) {
        digitalWrite(PHASE_PINS[i], LOW);
    }
}
