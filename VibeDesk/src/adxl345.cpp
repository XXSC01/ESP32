#include "adxl345.h"
#include "config.h"
#include <Wire.h>

// ADXL345 register addresses used by this driver.
static const uint8_t REG_DEVID      = 0x00;
static const uint8_t REG_BW_RATE    = 0x2C;
static const uint8_t REG_POWER_CTL  = 0x2D;
static const uint8_t REG_DATA_FORMAT = 0x31;
static const uint8_t REG_DATAX0     = 0x32;

bool Adxl345::writeReg(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(VB_ADXL_ADDR);
    Wire.write(reg);
    Wire.write(value);
    return Wire.endTransmission() == 0;
}

bool Adxl345::readReg(uint8_t reg, uint8_t& value) {
    Wire.beginTransmission(VB_ADXL_ADDR);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom(VB_ADXL_ADDR, 1) != 1) return false;
    value = Wire.read();
    return true;
}

bool Adxl345::begin() {
    uint8_t devId = 0;
    readReg(REG_DEVID, devId);

    writeReg(REG_POWER_CTL, 0x00);   // standby before configuration
    writeReg(REG_BW_RATE, 0x0A);     // 100 Hz output data rate
    writeReg(REG_DATA_FORMAT, 0x11);  // full resolution, +/-4 g range
    writeReg(REG_POWER_CTL, 0x08);   // measurement mode

    fault_ = (devId != 0xE5);
    return !fault_;
}

bool Adxl345::readSample(float& ax, float& ay, float& az) {
    Wire.beginTransmission(VB_ADXL_ADDR);
    Wire.write(REG_DATAX0);
    if (Wire.endTransmission(false) != 0) {
        fault_ = true;
        return false;
    }

    uint8_t raw[6];
    if (Wire.requestFrom(VB_ADXL_ADDR, 6) != 6) {
        fault_ = true;
        return false;
    }
    for (uint8_t i = 0; i < 6; ++i) raw[i] = Wire.read();

    int16_t x = static_cast<int16_t>(raw[0]) | (static_cast<int16_t>(raw[1]) << 8);
    int16_t y = static_cast<int16_t>(raw[2]) | (static_cast<int16_t>(raw[3]) << 8);
    int16_t z = static_cast<int16_t>(raw[4]) | (static_cast<int16_t>(raw[5]) << 8);

    // Full-resolution +/-4 g mode: 3.9 mg per LSB (1/320 g).
    ax = x / 320.0F;
    ay = y / 320.0F;
    az = z / 320.0F;

    fault_ = false;
    return true;
}
