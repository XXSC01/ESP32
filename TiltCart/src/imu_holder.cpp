#include "imu_holder.h"
#include "config.h"
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

static Adafruit_MPU6050 imu;

bool ImuHolder::begin() {
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
    sensorOk_ = imu.begin(MPU6050_ADDR, &Wire);
    if (!sensorOk_) {
        Serial.println("[IMU] MPU6050 init failed; motor output will be stopped.");
        return false;
    }
    imu.setAccelerometerRange(MPU6050_RANGE_8_G);
    imu.setGyroRange(MPU6050_RANGE_500_DEG);
    Serial.println("[IMU] MPU6050 ready.");
    calibrateZero();
    return true;
}

void ImuHolder::calibrateZero() {
    ImuReading sample = read();
    if (sample.valid) {
        zeroPitch_ = sample.pitch;
        zeroRoll_ = sample.roll;
    }
}

ImuReading ImuHolder::read() {
    ImuReading result;
    result.readAt = millis();

    if (!sensorOk_) {
        result.valid = false;
        return result;
    }

    sensors_event_t accel;
    sensors_event_t gyro;
    sensors_event_t temp;
    if (!imu.getEvent(&accel, &gyro, &temp)) {
        sensorOk_ = false;
        result.valid = false;
        return result;
    }

    // Simple accelerometer-only tilt estimate. Gyro bias removal can be added
    // later; this implementation avoids blocking filtering and remains safe.
    float axG = accel.acceleration.x / 9.80665f;
    float ayG = accel.acceleration.y / 9.80665f;
    float azG = accel.acceleration.z / 9.80665f;
    float gravityLength = sqrtf(axG * axG + ayG * ayG + azG * azG);
    if (gravityLength < 0.5f || gravityLength > 1.5f) {
        result.valid = false;
        return result;
    }

    result.pitch = atan2(axG, azG) * 180.0f / PI - zeroPitch_;
    result.roll = atan2(ayG, azG) * 180.0f / PI - zeroRoll_;
    result.valid = true;
    return result;
}
