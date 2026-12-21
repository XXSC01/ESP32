#pragma once
#include <Arduino.h>

class MotorDriver {
public:
    void begin();
    void forward();
    void backward();
    void pivotLeft();
    void pivotRight();
    void stop();

private:
    void driveSide(int in1, int in2, bool forward, bool reverse);
};
