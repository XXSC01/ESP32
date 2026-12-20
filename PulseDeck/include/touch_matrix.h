#ifndef TOUCH_MATRIX_H
#define TOUCH_MATRIX_H

#include <Arduino.h>

class TouchMatrix {
public:
    void begin();
    // Reads the module; updates pressed set and debounce state.
    void update();
    bool isPressed(uint8_t key) const;
    // Key index (0..15) that became pressed this loop, or -1.
    int8_t newPress() const { return newPress_; }
    // Key index currently held down, or -1 when nothing held.
    int8_t heldKey() const { return heldKey_; }
    uint16_t pressedMask() const { return pressedMask_; }

private:
    uint16_t rawMask_ = 0;
    uint16_t pressedMask_ = 0;
    uint16_t lastMask_ = 0;
    unsigned long lastChangeMs_ = 0;
    int8_t newPress_ = -1;
    int8_t heldKey_ = -1;

    uint16_t readRaw();
};

#endif // TOUCH_MATRIX_H
