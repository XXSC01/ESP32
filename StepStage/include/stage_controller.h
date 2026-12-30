#pragma once

#include <Arduino.h>
#include "stepper_driver.h"

// ---------------------------------------------------------------------------
// StageController: position model for a single-axis stepper stage.
//
// The controller keeps a current position and a target position. Each update
// tick advances the carriage by at most one half-step toward the target, so
// the main loop never blocks on a long move. Limit switches stop travel at
// either end; engaging the home switch during a homing run resets the
// position counter to zero.
// ---------------------------------------------------------------------------

enum class StageDirection : int8_t {
    Stopped  = 0,
    Forward  = 1,
    Backward = -1
};

class StageController {
public:
    void begin(StepperDriver& driver);

    // Jog the target by +/- steps, clamped to the software travel range.
    void jog(int steps);

    // Start a homing run toward the home switch.
    void goHome();

    // Non-blocking motion update; call every loop iteration.
    void update();

    // Position accessors.
    long position() const { return _position; }
    long target() const { return _target; }
    bool moving() const { return _moving; }
    StageDirection direction() const { return _direction; }
    bool homeHit() const { return _homeHit; }
    bool farHit() const { return _farHit; }
    bool fault() const { return _fault; }
    unsigned long stepsMoved() const { return _stepsMoved; }
    bool homing() const { return _homing; }

    // Restore a persisted position (clamped to the valid range).
    void restorePosition(long saved);

    // True after a move has settled at the target; cleared by the caller.
    bool settledAndDirty() const { return _settledDirty; }
    void clearSettledDirty() { _settledDirty = false; }

private:
    void readSwitches();
    void clampTarget();
    void stopMotion();

    StepperDriver* _driver = nullptr;

    long _position = 0;
    long _target = 0;
    bool _moving = false;
    StageDirection _direction = StageDirection::Stopped;
    bool _homing = false;

    bool _homeHit = false;
    bool _farHit = false;
    bool _fault = false;

    unsigned long _lastStepMs = 0;
    unsigned long _stepsMoved = 0;
    bool _settledDirty = false;

    // Switch debounce state.
    bool _homeRaw = false;
    bool _farRaw = false;
    unsigned long _homeChangeMs = 0;
    unsigned long _farChangeMs = 0;
};
