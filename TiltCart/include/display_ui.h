#ifndef DISPLAY_UI_H
#define DISPLAY_UI_H

#include <Arduino.h>
#include "motion_controller.h"
#include "safety_monitor.h"
#include "ultrasonic.h"

class DisplayPanel {
public:
    void begin();
    void render(CartMode mode, const MotionCommand &motion, const ImuReading &imu,
                const UltrasonicSensor &ultrasonic, const SafetyState &safety);

private:
    bool initialized_ = false;
    uint32_t lastRenderSecond_ = UINT32_MAX;
};

#endif // DISPLAY_UI_H
