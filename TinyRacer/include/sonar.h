#pragma once
#include <Arduino.h>

class Sonar {
public:
    void begin(int trigPin, int echoPin);
    float distanceCm();

private:
    int trig_ = -1;
    int echo_ = -1;
};
