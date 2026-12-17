#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

struct SensorData {
    float temperatureC;
    float humidity;
    float lightLux;
    bool tempOk;
    bool humOk;
    bool lightOk;
};

class Sensors {
public:
    void begin();
    void read(SensorData &out);

private:
    SensorData last_;
    bool initialized_ = false;
};

#endif // SENSORS_H
