#include "hx711_sensor.h"

Hx711Sensor::Hx711Sensor(int dtPin, int sckPin, unsigned long timeoutUs)
    : _dtPin(dtPin), _sckPin(sckPin), _timeoutUs(timeoutUs), _lastReady(false) {}

void Hx711Sensor::begin() {
    pinMode(_dtPin, INPUT);
    pinMode(_sckPin, OUTPUT);
    digitalWrite(_sckPin, LOW);
    _lastReady = false;
}

bool Hx711Sensor::readRaw(long &value) {
    // DT 拉低表示数据就绪。等待期间不做时钟翻转。
    unsigned long start = micros();
    while (digitalRead(_dtPin) == HIGH) {
        if ((micros() - start) > _timeoutUs) {
            _lastReady = false;
            return false;
        }
    }

    noInterrupts();

    // 24 个时钟脉冲，MSB 先出；每个脉冲高电平至少 0.2 us。
    long raw = 0;
    for (uint8_t i = 0; i < 24; ++i) {
        digitalWrite(_sckPin, HIGH);
        delayMicroseconds(1);
        raw <<= 1;
        digitalWrite(_sckPin, LOW);
        delayMicroseconds(1);
        if (digitalRead(_dtPin) == HIGH) {
            raw |= 1L;
        }
    }

    // 第 25 个脉冲选择通道 A、增益 128（上电默认即此配置）。
    digitalWrite(_sckPin, HIGH);
    delayMicroseconds(1);
    digitalWrite(_sckPin, LOW);
    delayMicroseconds(1);

    interrupts();

    // 24 位二补码符号扩展。
    if (raw & 0x800000L) {
        raw |= ~0xFFFFFFL;
    }

    value = raw;
    _lastReady = true;
    return true;
}

long Hx711Sensor::readAverage(uint8_t n, bool *ok) {
    if (n == 0) {
        n = 1;
    }

    long sum = 0;
    uint8_t got = 0;
    bool allOk = true;

    for (uint8_t i = 0; i < n; ++i) {
        long v = 0;
        if (readRaw(v)) {
            sum += v;
            ++got;
        } else {
            allOk = false;
        }
    }

    if (ok != nullptr) {
        *ok = allOk && (got > 0);
    }

    return (got > 0) ? (sum / got) : 0;
}
