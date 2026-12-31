#include "serial_telemetry.h"
#include "config.h"

#include "fan_controller.h"
#include "ntc_sensor.h"
#include "tachometer.h"
#include "fan_network.h"

void SerialTelemetry::begin() {
    Serial.begin(FP_SERIAL_BAUD);
}

void SerialTelemetry::update(uint32_t nowMs,
                             const FanController& fan,
                             const NtcSensor& sensor,
                             const Tachometer& tach,
                             const FanNetwork& network) {
    if (nowMs - lastEmitMs_ < FP_TELEMETRY_MS) {
        return;
    }
    lastEmitMs_ = nowMs;

    String json = "{";
    json += "\"device\":\"" + String(FP_DEVICE_NAME) + "\",";
    json += "\"uptime_ms\":" + String(nowMs) + ",";
    json += "\"wifi\":" + String(network.wifiConnected() ? 1 : 0) + ",";
    json += "\"ip\":" + network.ip() + ",";
    json += "\"rssi\":" + String(network.rssi()) + ",";
    json += "\"temp_c\":" + String(sensor.temperatureC(), 2) + ",";
    json += "\"temp_valid\":" + String(sensor.valid() ? 1 : 0) + ",";
    json += "\"duty\":" + String(fan.dutyPercent()) + ",";
    json += "\"rpm\":" + String(tach.rpm()) + ",";
    json += "\"mode\":\"" + String(fan.modeName()) + "\",";
    json += "\"target_c\":" + String(fan.targetTemp(), 1) + ",";
    json += "\"cooling\":" + String(fan.cooling() ? 1 : 0) + ",";
    json += "\"sensor_fault\":" + String(fan.sensorFault() ? 1 : 0);
    json += "}";

    Serial.println(json);
}
