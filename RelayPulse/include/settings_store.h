#ifndef SETTINGS_STORE_H
#define SETTINGS_STORE_H

#include <Arduino.h>
#include <Preferences.h>
#include "relay_channel.h"

class SettingsStore {
public:
    bool begin();
    void saveChannel(uint8_t index, const RelayChannel &channel);
    void loadChannel(uint8_t index, RelayChannel &channel);
    void saveRuntime(uint8_t index, const RelayChannel &channel);
    void loadRuntime(uint8_t index, RelayChannel &channel);

private:
    Preferences prefs_;
};

#endif // SETTINGS_STORE_H
