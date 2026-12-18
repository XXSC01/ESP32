#ifndef DISPLAY_UI_H
#define DISPLAY_UI_H

#include <Arduino.h>
#include "motion_controller.h"
#include "imu_holder.h"
#include "ultrasonic.h"
#include "safety_monitor.h"

class DisplayPanel {
public:
    void begin();
    void render(CartMode mode, const MotionCommand &motion, const ImuReading &imu,
                const UltrasonicSensor &ultrasonic, const SafetyState &safety);

private:
#if USE_OLED
    bool initialized_ = false;
    unsigned long lastRenderSecond_ = 0;
#endif
};

#endif // DISPLAY_UI_H
