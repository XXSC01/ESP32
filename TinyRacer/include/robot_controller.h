#pragma once
#include <Arduino.h>
#include "motor_driver.h"
#include "sonar.h"

enum class Motion : uint8_t { Stop, Forward, Backward, Left, Right };
enum class ControlMode : uint8_t { Manual, Auto };

class RobotController {
public:
    void begin(MotorDriver* motors, Sonar* sonar);
    void handleCommand(const String& cmd);
    void loop();
    String telemetryJson(const String& ip) const;

private:
    MotorDriver* motors_ = nullptr;
    Sonar* sonar_ = nullptr;
    Motion motion_ = Motion::Stop;
    ControlMode mode_ = ControlMode::Manual;
    float distanceCm_ = 0.0F;
    int avoidPhase_ = 0;
    uint32_t phaseStartMs_ = 0;

    void applyManualMotion();
    void autoStep();
    static const char* motionName(Motion m);
};
