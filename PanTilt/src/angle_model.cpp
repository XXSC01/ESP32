#include "angle_model.h"
#include "config.h"

void AngleModel::begin() {
    targetYaw_   = PT_ANGLE_CENTER;
    targetPitch_ = PT_ANGLE_CENTER;
    currentYaw_   = PT_ANGLE_CENTER;
    currentPitch_ = PT_ANGLE_CENTER;
    targetChanged_ = false;
}

int AngleModel::clampAngle(int angle) const {
    if (angle < PT_ANGLE_MIN) return PT_ANGLE_MIN;
    if (angle > PT_ANGLE_MAX) return PT_ANGLE_MAX;
    return angle;
}

void AngleModel::moveYaw(int direction) {
    int next = clampAngle(targetYaw_ + direction * PT_BUTTON_STEP);
    if (next != targetYaw_) {
        targetYaw_ = next;
        targetChanged_ = true;
    }
}

void AngleModel::movePitch(int direction) {
    int next = clampAngle(targetPitch_ + direction * PT_BUTTON_STEP);
    if (next != targetPitch_) {
        targetPitch_ = next;
        targetChanged_ = true;
    }
}

void AngleModel::resetCenter() {
    setTarget(PT_ANGLE_CENTER, PT_ANGLE_CENTER);
}

void AngleModel::setTarget(int yaw, int pitch) {
    targetYaw_  = clampAngle(yaw);
    targetPitch_ = clampAngle(pitch);
    targetChanged_ = true;
}

void AngleModel::setCurrent(int yaw, int pitch) {
    currentYaw_   = clampAngle(yaw);
    currentPitch_ = clampAngle(pitch);
}

bool AngleModel::motionComplete() const {
    return currentYaw_ == targetYaw_ && currentPitch_ == targetPitch_;
}

void AngleModel::updateCurrent() {
    if (currentYaw_ < targetYaw_) {
        currentYaw_ = min(targetYaw_, currentYaw_ + PT_MOTION_STEP);
    } else if (currentYaw_ > targetYaw_) {
        currentYaw_ = max(targetYaw_, currentYaw_ - PT_MOTION_STEP);
    }

    if (currentPitch_ < targetPitch_) {
        currentPitch_ = min(targetPitch_, currentPitch_ + PT_MOTION_STEP);
    } else if (currentPitch_ > targetPitch_) {
        currentPitch_ = max(targetPitch_, currentPitch_ - PT_MOTION_STEP);
    }
}
