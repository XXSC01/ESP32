#ifndef IMU_HOLDER_H
#define IMU_HOLDER_H

#include <Arduino.h>

struct ImuReading {
    float pitch = 0.0f;      // forward/backward tilt, degrees
    float roll = 0.0f;       // left/right tilt, degrees
    bool valid = false;
    unsigned long readAt = 0;
};

class ImuHolder {
public:
    bool begin();
    ImuReading read();
    void calibrateZero();
    bool sensorOk() const { return sensorOk_; }

private:
    bool sensorOk_ = false;
    float zeroPitch_ = 0.0f;
    float zeroRoll_ = 0.0f;
};

#endif // IMU_HOLDER_H
