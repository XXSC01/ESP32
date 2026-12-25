#pragma once

#include <Arduino.h>
#include "gripper_model.h"

// FeedbackPanel drives a common-cathode RGB LED and a passive buzzer. The RGB
// colour reflects the grip state and motion, while the buzzer emits short
// non-blocking beeps on grip and wrist actions. Timing is handled with
// millis() so the main loop is never delayed by tone blocking.
class FeedbackPanel {
public:
    void begin();
    void update(const GripperModel& model);

private:
    uint32_t beepEndMs_ = 0;

    void setRgb(uint8_t r, uint8_t g, uint8_t b);
    void beepFor(uint16_t ms);
};
