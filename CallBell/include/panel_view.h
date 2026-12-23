#pragma once
#include "oled_display.h"
#include "bell_queue.h"
#include "bell_settings.h"

// Screen state machine for the OLED panel. Screen 0 is the queue overview;
// screen 1 shows terminal settings. The overview short-press acknowledges the
// head of the queue; the settings short-press returns to the overview.
class PanelView {
public:
    void     begin(OledDisplay* oled, BellQueue* queue, BellSettings* settings);
    void     onShortPress();
    void     toggleScreen();
    void     render(bool muted, const String& ip);

private:
    OledDisplay*  oled_ = nullptr;
    BellQueue*    queue_ = nullptr;
    BellSettings* settings_ = nullptr;
    uint8_t       screen_ = 0;
    bool          muted_ = false;
    String        ip_;

    void renderOverview();
    void renderSettings();
};
