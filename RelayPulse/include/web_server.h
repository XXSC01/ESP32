#ifndef WEB_SERVER_H
#define WEB_SERVER_H

#include <Arduino.h>
#include <WebServer.h>
#include <ArduinoJson.h>
#include "relay_channel.h"
#include "settings_store.h"

class RelayWebServer {
public:
    void begin(RelayChannel channels[4], SettingsStore *store);
    void handle();

private:
    WebServer server_;
    RelayChannel *channels_ = nullptr;
    SettingsStore *store_ = nullptr;

    void handleIndex();
    void handleStatus();
    void handleConfig();
    void handleAction();
    void channelJson(RelayChannel &ch, uint8_t index, String &out);
    void sendJson(bool ok, const char *message = nullptr);
};

#endif // WEB_SERVER_H
