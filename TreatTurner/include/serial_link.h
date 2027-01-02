#pragma once

#include <Arduino.h>

class SerialLink {
public:
    void begin(uint32_t baud);
    bool readCommand(String& command);
    void printLine(const String& line);
    void publishTelemetry(uint32_t uptimeMs, const char* state, float angle,
                          uint32_t count, float homeAngle,
                          float dispenseAngle, bool busy);

private:
    String _buffer;
};
