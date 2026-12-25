#pragma once

#include <Arduino.h>
#include "config.h"

// Logical grip state exposed to the display, feedback and telemetry layers.
enum class GripState : uint8_t {
    Open = 0,
    Shut = 1
};

// GripperModel owns the pose state machine: grip open/shut target, wrist
// target and current angles, and the smooth current-to-target motion. It is
// pure logic with no pin access; the servo link, buttons, screen, feedback
// and telemetry layers read from it.
class GripperModel {
public:
    void begin();

    // User actions.
    void toggleGrip();
    void wristUp();
    void wristDown();

    // Advance current angles toward their targets. Call once per servo tick.
    void update();

    // Read-only state.
    bool moving() const { return moving_; }
    GripState gripState() const { return grip_; }
    int gripTargetAngle() const;
    int gripAngle() const { return gripCurrent_; }
    int wristTarget() const { return wristTarget_; }
    int wristAngle() const { return wristCurrent_; }

    // Event flags set by the most recent user action; cleared by
    // clearEvents() after consumers have read them.
    bool gripChanged() const { return gripChanged_; }
    bool wristChanged() const { return wristChanged_; }
    void clearEvents();

private:
    GripState grip_ = GripState::Open;
    int gripCurrent_ = 0;
    int wristTarget_ = DC_WRIST_CENTER;
    int wristCurrent_ = DC_WRIST_CENTER;
    bool moving_ = false;
    bool gripChanged_ = false;
    bool wristChanged_ = false;

    static void advance(int &current, int target);
};
