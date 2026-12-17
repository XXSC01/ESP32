#include "sensors.h"
#include "config.h"
#include <Wire.h>
#include <DHT.h>
#include <BH1750.h>

static DHT dht(PIN_DHT, DHT_TYPE);
static BH1750 bh1750(BH1750_ADDR);

void Sensors::begin() {
    dht.begin();
    // Wire is already initialized in setup() before this call.
    if (!bh1750.begin(BH1750::CONTINUOUS_HIGH_RES_MODE, BH1750_ADDR, &Wire)) {
        Serial.println("[Sensors] BH1750 init failed; light readings will be invalid.");
    }
    initialized_ = true;
    last_ = SensorData{};
}

void Sensors::read(SensorData &out) {
    if (!initialized_) {
        out = SensorData{};
        return;
    }

    // Keep previous valid values; only overwrite when a fresh read succeeds.
    out = last_;

    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t)) {
        out.temperatureC = t;
        out.tempOk = true;
    } else {
        out.tempOk = false;
    }
    if (!isnan(h)) {
        out.humidity = h;
        out.humOk = true;
    } else {
        out.humOk = false;
    }

    // claws/BH1750 returns lux on success; -1.0 = no valid reading, -2.0 = not configured.
    float lux = bh1750.readLightLevel();
    if (lux >= 0.0f) {
        out.lightLux = lux;
        out.lightOk = true;
    } else {
        out.lightOk = false;
    }

    last_ = out;
}
