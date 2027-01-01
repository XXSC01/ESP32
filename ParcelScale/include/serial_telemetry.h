#pragma once

#include <Arduino.h>

// 串口 JSON 遥测与下行命令接收。
// 上行每行一个 JSON 对象，便于 Python 监控脚本解析；
// 下行按行读取文本命令（tare / cal <克> / unit g|kg / reset）。

class SerialTelemetry {
public:
    void begin(unsigned long baud);

    void publish(uint32_t uptimeMs, long raw, float weightG,
                 bool calibrated, bool stable, bool overload,
                 bool sensorOk, uint8_t unit, float smoothedG);

    // 取出一条完整下行命令（已去除首尾空白与换行）。无命令返回 false。
    bool pollCommand(String &command);

private:
    String _rxBuffer;
};
