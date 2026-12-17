#include "sensors.h"
#include "config.h"
#include <DHT.h>
#include <Adafruit_BH1750.h>

static DHT dht(PIN_DHT, DHT_TYPE);
static Adafruit_BH1750 bh1750;

void Sensors::begin() {
    dht.begin();
    if (!bh1750.begin(BH1750_ADDR)) {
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

    float lux;
    if (bh1750.readLightLevel(lux)) {
        out.lightLux = lux;
        out.lightOk = true;
    } else {
        out.lightOk = false;
    }

    last_ = out;
}
