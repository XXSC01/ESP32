#ifndef DISPLAY_UI_H
#define DISPLAY_UI_H

#include <Arduino.h>
#include "relay_channel.h"

class DisplayPanel {
public:
    void begin();
    void render(const RelayChannel channels[4], const char *wifiStatus);

private:
    bool initialized_ = false;
    uint32_t lastRenderSecond_ = UINT32_MAX;
};

#endif // DISPLAY_UI_H
