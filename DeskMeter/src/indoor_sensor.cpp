#include "indoor_sensor.h"
#include "config.h"

bool IndoorSensor::begin() {
    pinMode(DM_PIN_LDR, INPUT);
    analogReadResolution(12);
    fault_ = false;
    return true;
}

bool IndoorSensor::read(float& tempC, int& lightPct) {
    tempC = temperatureRead();
    int raw = analogRead(DM_PIN_LDR);
    lightPct = map(raw, 0, 4095, 0, 100);
    // NaN or an out-of-range reading means the internal sensor failed.
    if (isnan(tempC) || tempC < -40.0F || tempC > 125.0F) {
        fault_ = true;
        return false;
    }
    fault_ = false;
    return true;
}
