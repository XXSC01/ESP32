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
    if (isnan(tempC)) {
        fault_ = true;
        return false;
    }
    fault_ = false;
    return true;
}
