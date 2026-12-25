#include "gripper_model.h"
#include "config.h"

void GripperModel::begin() {
    grip_ = GripState::Open;
    gripCurrent_ = DC_GRIP_OPEN_ANGLE;
    wristTarget_ = DC_WRIST_CENTER;
    wristCurrent_ = DC_WRIST_CENTER;
    moving_ = false;
    gripChanged_ = false;
    wristChanged_ = false;
}

int GripperModel::gripTargetAngle() const {
    return grip_ == GripState::Open ? DC_GRIP_OPEN_ANGLE : DC_GRIP_SHUT_ANGLE;
}

void GripperModel::toggleGrip() {
    grip_ = (grip_ == GripState::Open) ? GripState::Shut : GripState::Open;
    gripChanged_ = true;
}

void GripperModel::wristUp() {
    int next = wristTarget_ + DC_WRIST_STEP;
    if (next > DC_WRIST_MAX) next = DC_WRIST_MAX;
    if (next != wristTarget_) {
        wristTarget_ = next;
        wristChanged_ = true;
    }
}

void GripperModel::wristDown() {
    int next = wristTarget_ - DC_WRIST_STEP;
    if (next < DC_WRIST_MIN) next = DC_WRIST_MIN;
    if (next != wristTarget_) {
        wristTarget_ = next;
        wristChanged_ = true;
    }
}

void GripperModel::advance(int &current, int target) {
    if (current < target) {
        current += DC_MOTION_STEP_DEG;
        if (current > target) current = target;
    } else if (current > target) {
        current -= DC_MOTION_STEP_DEG;
        if (current < target) current = target;
    }
}

void GripperModel::update() {
    advance(gripCurrent_, gripTargetAngle());
    advance(wristCurrent_, wristTarget_);

    const bool gripMoving = gripCurrent_ != gripTargetAngle();
    const bool wristMoving = wristCurrent_ != wristTarget_;
    moving_ = gripMoving || wristMoving;
}

void GripperModel::clearEvents() {
    gripChanged_ = false;
    wristChanged_ = false;
}
