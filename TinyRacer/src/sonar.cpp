#include "sonar.h"

void Sonar::begin(int trigPin, int echoPin) {
    trig_ = trigPin;
    echo_ = echoPin;
    pinMode(trig_, OUTPUT);
    pinMode(echo_, INPUT);
    digitalWrite(trig_, LOW);
}

float Sonar::distanceCm() {
    digitalWrite(trig_, LOW);
    delayMicroseconds(2);
    digitalWrite(trig_, HIGH);
    delayMicroseconds(10);
    digitalWrite(trig_, LOW);

    long duration = pulseIn(echo_, HIGH, 30000UL);
    if (duration == 0) return 999.0F;
    return duration / 58.2F;
}
