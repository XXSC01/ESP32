#include "robot_controller.h"
#include "config.h"

void RobotController::begin(MotorDriver* motors, Sonar* sonar) {
    motors_ = motors;
    sonar_ = sonar;
    motion_ = Motion::Stop;
    mode_ = ControlMode::Manual;
    distanceCm_ = 0.0F;
    avoidPhase_ = 0;
}

void RobotController::handleCommand(const String& raw) {
    String cmd = raw;
    cmd.toLowerCase();
    cmd.trim();

    if (cmd == "auto") {
        mode_ = ControlMode::Auto;
        avoidPhase_ = 0;
    } else if (cmd == "manual") {
        mode_ = ControlMode::Manual;
        motors_->stop();
    } else if (cmd == "forward") {
        motion_ = Motion::Forward;
    } else if (cmd == "back" || cmd == "backward") {
        motion_ = Motion::Backward;
    } else if (cmd == "left") {
        motion_ = Motion::Left;
    } else if (cmd == "right") {
        motion_ = Motion::Right;
    } else if (cmd == "stop") {
        motion_ = Motion::Stop;
        motors_->stop();
    }
}

void RobotController::applyManualMotion() {
    switch (motion_) {
        case Motion::Forward:  motors_->forward();    break;
        case Motion::Backward: motors_->backward();   break;
        case Motion::Left:     motors_->pivotLeft();  break;
        case Motion::Right:    motors_->pivotRight(); break;
        case Motion::Stop:     motors_->stop();       break;
    }
}

void RobotController::autoStep() {
    uint32_t now = millis();
    switch (avoidPhase_) {
        case 0:
            motors_->forward();
            if (distanceCm_ < TR_AVOID_CM) {
                motors_->backward();
                avoidPhase_ = 1;
                phaseStartMs_ = now;
            }
            break;
        case 1:
            if (now - phaseStartMs_ >= TR_REVERSE_MS) {
                motors_->pivotRight();
                avoidPhase_ = 2;
                phaseStartMs_ = now;
            }
            break;
        case 2:
            if (now - phaseStartMs_ >= TR_TURN_MS) {
                avoidPhase_ = 0;
            }
            break;
        default:
            avoidPhase_ = 0;
            break;
    }
}

void RobotController::loop() {
    if (sonar_) distanceCm_ = sonar_->distanceCm();
    if (mode_ == ControlMode::Auto) {
        autoStep();
    } else {
        applyManualMotion();
    }
}

const char* RobotController::motionName(Motion m) {
    switch (m) {
        case Motion::Forward:  return "forward";
        case Motion::Backward: return "backward";
        case Motion::Left:     return "left";
        case Motion::Right:    return "right";
        case Motion::Stop:     return "stop";
    }
    return "stop";
}

String RobotController::telemetryJson(const String& ip) const {
    String json;
    json.reserve(176);
    json = "{\"device\":\"";
    json += TR_DEVICE_NAME;
    json += "\",\"ip\":\"";
    json += ip;
    json += "\",\"mode\":\"";
    json += mode_ == ControlMode::Auto ? "auto" : "manual";
    json += "\",\"motion\":\"";
    json += motionName(motion_);
    json += "\",\"distance_cm\":";
    json += String(distanceCm_, 1);
    json += ",\"uptime_ms\":";
    json += millis();
    json += "}";
    return json;
}
