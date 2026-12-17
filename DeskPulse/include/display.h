#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include "sensors.h"
#include "led_status.h"

class DisplayPanel {
public:
    void begin();
    void render(const SensorData &data, StatusLevel level, bool focusMode);

private:
    bool initialized_ = false;
    const char *levelText(StatusLevel level) const;
};

#endif // DISPLAY_H
