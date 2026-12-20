#ifndef ANIMATION_ENGINE_H
#define ANIMATION_ENGINE_H

#include <Arduino.h>
#include "led_strip.h"
#include "light_sensor.h"

enum class AnimMode : uint8_t {
    Breath = 0,
    Chase = 1,
    Blink = 2,
    Pulse = 3
};

struct AnimState {
    AnimMode mode = AnimMode::Breath;
    bool frozen = false;
    int8_t lastTouch = -1;
    uint16_t hue = 0;
    uint8_t brightnessLevel = 1;
};

class AnimationEngine {
public:
    void begin(LedStrip *strip, LightSensor *light);
    void setMode(AnimMode mode);
    AnimMode mode() const { return state_.mode; }
    void toggleFreeze();
    bool frozen() const { return state_.frozen; }
    void onTouch(int8_t key);
    // Advance one frame; called every ANIM_FRAME_MS.
    void update(unsigned long now);
    const AnimState &state() const { return state_; }

private:
    LedStrip *strip_ = nullptr;
    LightSensor *light_ = nullptr;
    AnimState state_;
    // Pulse ripple queue: origin index and start timestamp.
    int8_t pulseOrigin_ = -1;
    unsigned long pulseStartedAt_ = 0;
    uint8_t chaseOffset_ = 0;

    void renderBreath(unsigned long now);
    void renderChase(unsigned long now);
    void renderBlink(unsigned long now);
    void renderPulse(unsigned long now);
    uint8_t safeBrightness() const;
};

#endif // ANIMATION_ENGINE_H
