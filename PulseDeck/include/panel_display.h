#ifndef PANEL_DISPLAY_H
#define PANEL_DISPLAY_H

#include <Arduino.h>
#include "animation_engine.h"
#include "light_sensor.h"

class PanelDisplay {
public:
    void begin();
    void render(const AnimState &anim, const LightSensor &light, int8_t touchKey);

private:
#if USE_OLED
    bool initialized_ = false;
    unsigned long lastRenderMs_ = 0;
#endif
};

#endif // PANEL_DISPLAY_H
