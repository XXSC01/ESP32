#pragma once
#include <Arduino.h>
#include "config.h"

// Holds target and current yaw/pitch angles. The model only stores and
// clamps angles; PWM generation belongs to ServoPlatform and button
// decoding belongs to InputControl.
class AngleModel {
public:
    void begin();

    int targetYaw() const    { return targetYaw_; }
    int targetPitch() const   { return targetPitch_; }
    int currentYaw() const    { return currentYaw_; }
    int currentPitch() const  { return currentPitch_; }

    void moveYaw(int direction);    // -1 left, +1 right
    void movePitch(int direction);  // -1 down, +1 up
    void resetCenter();

    void setTarget(int yaw, int pitch);
    void setCurrent(int yaw, int pitch);

    bool targetChanged() const { return targetChanged_; }
    void clearTargetChanged()   { targetChanged_ = false; }

    bool motionComplete() const;
    void updateCurrent();

private:
    int clampAngle(int angle) const;

    int targetYaw_   = PT_ANGLE_CENTER;
    int targetPitch_  = PT_ANGLE_CENTER;
    int currentYaw_   = PT_ANGLE_CENTER;
    int currentPitch_ = PT_ANGLE_CENTER;
    bool targetChanged_ = false;
};
