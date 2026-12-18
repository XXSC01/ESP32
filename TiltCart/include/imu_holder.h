#ifndef IMU_HOLDER_H
#define IMU_HOLDER_H

#include <Arduino.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

struct ImuReading {
    float pitch = 0.0f;
    float roll = 0.0f;
    bool valid = false;
    unsigned long readAt = 0;
};

class ImuHolder {
public:
    bool begin();
    ImuReading read();
    void calibrateZero();

private:
    bool sensorOk_ = false;
    float zeroPitch_ = 0.0f;
    float zeroRoll_ = 0.0f;
};

#endif // IMU_HOLDER_H
