#include "ultrasonic.h"
#include "config.h"

void UltrasonicSensor::begin() {
    pinMode(ULTRA_TRIG_PIN, OUTPUT);
    pinMode(ULTRA_ECHO_PIN, INPUT);
    digitalWrite(ULTRA_TRIG_PIN, LOW);
}

float UltrasonicSensor::readDistanceCm() {
    unsigned long now = millis();

    if (!waitingEcho_ && now - lastTrigger_ >= 60) {
        digitalWrite(ULTRA_TRIG_PIN, HIGH);
        delayMicroseconds(10);
        digitalWrite(ULTRA_TRIG_PIN, LOW);
        waitingEcho_ = true;
        pulseStart_ = now;
        lastTrigger_ = now;
    }

    if (waitingEcho_) {
        unsigned long duration = pulseIn(ULTRA_ECHO_PIN, HIGH, ULTRA_TIMEOUT_US);
        waitingEcho_ = false;

        if (duration > 0) {
            // Sound speed: ~343 m/s; cm = microseconds / 58.
            lastDistanceCm_ = duration / 58.0f;
            if (lastDistanceCm_ <= OBSTACLE_DISTANCE_CM) {
                closeSamples_++;
                if (closeSamples_ >= OBSTACLE_SAMPLES) obstacle_ = true;
            } else {
                closeSamples_ = 0;
                obstacle_ = false;
            }
        } else {
            // Timeout: keep the last obstacle state and wait for the next sample.
        }
    }

    return lastDistanceCm_;
}
