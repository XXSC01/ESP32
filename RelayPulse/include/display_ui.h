#ifndef DISPLAY_UI_H
#define DISPLAY_UI_H

#include <Arduino.h>
#include "relay_channel.h"

class DisplayPanel {
public:
    void begin();
    void render(RelayChannel channels[4], const String &wifiStatus);

private:
#if USE_OLED
    bool initialized_ = false;
#endif
};

#endif // DISPLAY_UI_H
