#include "fan_network.h"
#include "config.h"

#include <WiFi.h>

#include "fan_controller.h"
#include "ntc_sensor.h"
#include "tachometer.h"

namespace {

// Self-contained dark web panel. No external CDN / fonts / images, so it works
// fully offline on the LAN.
const char INDEX_HTML[] PROGMEM = R"HTML(
<!doctype html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>FanPilot 温控风扇</title>
<style>
  :root { color-scheme: dark; }
  * { box-sizing: border-box; }
  body { margin:0; padding:24px; background:#0f1420; color:#e6edf3;
         font-family:system-ui,-apple-system,"Segoe UI",Roboto,"PingFang SC","Microsoft YaHei",sans-serif; }
  .card { max-width:580px; margin:0 auto; background:#182030; border:1px solid #2a3550;
          border-radius:14px; padding:22px; }
  h1 { font-size:20px; margin:0 0 4px; }
  .sub { color:#8b98ad; font-size:13px; margin-bottom:18px; }
  .metric { display:flex; justify-content:space-between; align-items:center;
            background:#0f1626; border:1px solid #222c42; border-radius:10px;
            padding:10px 14px; margin:8px 0; font-variant-numeric:tabular-nums; }
  .metric b { font-size:16px; }
  .row { display:flex; gap:10px; flex-wrap:wrap; align-items:center; margin:16px 0; }
  button { border:1px solid #33415e; background:#202b42; color:#e6edf3;
           border-radius:9px; padding:9px 16px; font-size:14px; cursor:pointer; }
  button:hover { border-color:#4d6390; }
  button.active { background:#2f6fed; border-color:#2f6fed; color:#fff; }
  input[type=range] { flex:1; min-width:180px; accent-color:#2f6fed; }
  input[type=number] { width:84px; background:#0f1626; border:1px solid #33415e;
                      color:#e6edf3; border-radius:8px; padding:7px 9px; }
  .fault { color:#ff7b72; font-size:13px; min-height:18px; margin-top:6px; }
  label { font-size:14px; color:#c4d0e0; }
</style>
</head>
<body>
<div class="card">
  <h1>FanPilot 温控风扇</h1>
  <div class="sub">局域网 PWM 风扇控制器 · <span id="ip">--</span></div>

  <div class="metric"><span>环境温度</span><b id="temp">--</b></div>
  <div class="metric"><span>风扇转速</span><b id="rpm">--</b></div>
  <div class="metric"><span>当前占空比</span><b id="duty">--</b></div>
  <div class="metric"><span>运行模式</span><b id="mode">--</b></div>

  <div class="row">
    <button data-mode="off">关闭</button>
    <button data-mode="manual">手动</button>
    <button data-mode="auto">自动温控</button>
  </div>

  <div class="row">
    <label>手动占空比 <b id="dutyVal">40%</b></label>
    <input id="dutySlider" type="range" min="0" max="100" value="40">
  </div>

  <div class="row">
    <label>目标温度 <input id="target" type="number" step="0.5" min="10" max="45" value="26"> °C</label>
  </div>

  <div class="fault" id="fault"></div>
</div>

<script>
function post(params) {
  fetch('/control?' + new URLSearchParams(params), { method: 'POST' })
    .then(function(r){ return r.json(); }).catch(function(){});
}
function setActive(m) {
  document.querySelectorAll('[data-mode]').forEach(function(b){
    b.classList.toggle('active', b.dataset.mode === m);
  });
}
async function load() {
  try {
    var d = await (await fetch('/status')).json();
    document.getElementById('temp').textContent = d.temp_c.toFixed(1) + ' °C';
    document.getElementById('rpm').textContent = d.rpm + ' rpm';
    document.getElementById('duty').textContent = d.duty + ' %';
    document.getElementById('mode').textContent = d.mode;
    document.getElementById('ip').textContent = d.ip;
    document.getElementById('dutyVal').textContent = d.duty + '%';
    var slider = document.getElementById('dutySlider');
    if (document.activeElement !== slider) slider.value = d.duty;
    document.getElementById('target').value = d.target_c;
    setActive(d.mode);
    document.getElementById('fault').textContent =
      d.sensor_fault ? '温度传感器异常，自动模式已强制全速运行' : '';
  } catch (e) { /* keep last values */ }
}
document.querySelectorAll('[data-mode]').forEach(function(b){
  b.addEventListener('click', function(){ post({ mode: b.dataset.mode }); });
});
document.getElementById('dutySlider').addEventListener('change', function(e){
  post({ duty: e.target.value });
});
document.getElementById('target').addEventListener('change', function(e){
  post({ target: e.target.value });
});
setInterval(load, 1000);
load();
</script>
</body>
</html>
)HTML";

}  // namespace

FanNetwork::FanNetwork(FanController& fan, NtcSensor& sensor, Tachometer& tach)
    : fan_(fan), sensor_(sensor), tach_(tach), server_(FP_HTTP_PORT) {}

void FanNetwork::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.setHostname(FP_HOSTNAME);
    WiFi.begin(FP_WIFI_SSID, FP_WIFI_PASSWORD);

    server_.on("/", HTTP_GET, [this]() { handleRoot(); });
    server_.on("/status", HTTP_GET, [this]() { handleStatus(); });
    server_.on("/control", HTTP_ANY, [this]() { handleControl(); });
    server_.begin();

    udp_.begin(FP_UDP_COMMAND_PORT);
}

bool FanNetwork::wifiConnected() const {
    return WiFi.status() == WL_CONNECTED;
}

String FanNetwork::statusJson() const {
    String json = "{";
    json += "\"device\":\"" + String(FP_DEVICE_NAME) + "\",";
    json += "\"ip\":\"" + ip_ + "\",";
    json += "\"rssi\":" + String(rssi_) + ",";
    json += "\"uptime_ms\":" + String(millis()) + ",";
    json += "\"temp_c\":" + String(sensor_.temperatureC(), 1) + ",";
    json += "\"temp_valid\":" + String(sensor_.valid() ? 1 : 0) + ",";
    json += "\"duty\":" + String(fan_.dutyPercent()) + ",";
    json += "\"rpm\":" + String(tach_.rpm()) + ",";
    json += "\"mode\":\"" + String(fan_.modeName()) + "\",";
    json += "\"target_c\":" + String(fan_.targetTemp(), 1) + ",";
    json += "\"cooling\":" + String(fan_.cooling() ? 1 : 0) + ",";
    json += "\"sensor_fault\":" + String(fan_.sensorFault() ? 1 : 0) + ",";
    json += "\"wifi\":" + String(wifiConnected() ? 1 : 0);
    json += "}";
    return json;
}

void FanNetwork::handleRoot() {
    server_.send_P(200, "text/html", INDEX_HTML);
}

void FanNetwork::handleStatus() {
    server_.send(200, "application/json", statusJson());
}

bool FanNetwork::isNumericValue(const String& value) {
    if (value.length() == 0) return false;
    for (size_t i = 0; i < value.length(); ++i) {
        const char c = value[i];
        const bool ok = (c >= '0' && c <= '9') || c == '.' || c == '-' || c == '+';
        if (!ok) return false;
    }
    return true;
}

bool FanNetwork::applyPair(const String& key, const String& value) {
    String k = key;
    k.trim();
    k.toLowerCase();
    String v = value;
    v.trim();

    if (k == "mode" || k == "action") {
        String m = v;
        m.toLowerCase();
        if (m == "off" || m == "0") {
            fan_.setMode(FanMode::Off);
        } else if (m == "manual" || m == "on" || m == "1") {
            if (fan_.manualDuty() == 0) {
                fan_.setManualDuty(40);
            }
            fan_.setMode(FanMode::Manual);
        } else if (m == "auto" || m == "2") {
            fan_.setMode(FanMode::Auto);
        } else {
            return false;
        }
        return true;
    }

    if (k == "duty" || k == "speed" || k == "pwm") {
        if (!isNumericValue(v)) return false;
        const int duty = v.toInt();
        if (duty < 0 || duty > 100) return false;
        fan_.setManualDuty(static_cast<uint8_t>(duty));
        if (fan_.mode() == FanMode::Off) {
            fan_.setMode(FanMode::Manual);
        }
        return true;
    }

    if (k == "target" || k == "temp" || k == "target_c") {
        if (!isNumericValue(v)) return false;
        const float target = v.toFloat();
        if (target < 10.0f || target > 45.0f) return false;
        fan_.setTargetTemp(target);
        return true;
    }

    return false;
}

void FanNetwork::handleControl() {
    bool applied = false;
    for (int i = 0; i < server_.args(); ++i) {
        if (applyPair(server_.argName(i), server_.arg(i))) {
            applied = true;
        }
    }

    if (!applied) {
        server_.send(400, "application/json",
                     "{\"ok\":false,\"error\":\"no valid parameter "
                     "(mode|duty|target)\"}");
        return;
    }

    server_.send(200, "application/json", statusJson());
}

String FanNetwork::extractJsonString(const String& body, const char* key) {
    const String pattern = String("\"") + key + "\"";
    const int keyPos = body.indexOf(pattern);
    if (keyPos < 0) return String();
    const int colon = body.indexOf(':', keyPos + pattern.length());
    if (colon < 0) return String();
    const int q1 = body.indexOf('"', colon + 1);
    if (q1 < 0) return String();
    const int q2 = body.indexOf('"', q1 + 1);
    if (q2 < 0) return String();
    return body.substring(q1 + 1, q2);
}

String FanNetwork::extractJsonNumber(const String& body, const char* key) {
    const String pattern = String("\"") + key + "\"";
    const int keyPos = body.indexOf(pattern);
    if (keyPos < 0) return String();
    const int colon = body.indexOf(':', keyPos + pattern.length());
    if (colon < 0) return String();
    int start = colon + 1;
    while (start < static_cast<int>(body.length()) &&
           (body[start] == ' ' || body[start] == '\t')) {
        ++start;
    }
    int end = start;
    while (end < static_cast<int>(body.length()) &&
           (isDigit(body[end]) || body[end] == '.' ||
            body[end] == '-' || body[end] == '+')) {
        ++end;
    }
    if (end <= start) return String();
    return body.substring(start, end);
}

void FanNetwork::broadcastStatus() {
    udp_.beginPacket(IPAddress(255, 255, 255, 255), FP_UDP_BROADCAST_PORT);
    udp_.print(statusJson());
    udp_.endPacket();
}

void FanNetwork::handleUdp(uint32_t nowMs) {
    const int packetSize = udp_.parsePacket();
    if (packetSize > 0) {
        char buffer[256];
        const int len = udp_.read(buffer, sizeof(buffer) - 1);
        if (len > 0) {
            buffer[len] = '\0';
            String message = String(buffer);
            message.trim();

            if (message.startsWith("{")) {
                const String mode = extractJsonString(message, "mode");
                if (mode.length()) applyPair("mode", mode);
                const String duty = extractJsonNumber(message, "duty");
                if (duty.length()) applyPair("duty", duty);
                const String target = extractJsonNumber(message, "target");
                if (target.length()) applyPair("target", target);
            } else {
                const int space = message.indexOf(' ');
                String key = (space < 0) ? message : message.substring(0, space);
                String value = (space < 0) ? String() : message.substring(space + 1);
                key.trim();
                value.trim();
                key.toLowerCase();
                if (key != "status" && key != "?" && key.length() > 0) {
                    applyPair(key, value);
                }
            }

            // Reply to the sender with the current state.
            udp_.beginPacket(udp_.remoteIP(), udp_.remotePort());
            udp_.print(statusJson());
            udp_.endPacket();
        }
    }

    if (wifiConnected() &&
        (nowMs - lastBroadcastMs_ >= FP_UDP_PERIOD_MS)) {
        lastBroadcastMs_ = nowMs;
        broadcastStatus();
    }
}

void FanNetwork::update(uint32_t nowMs) {
    if (WiFi.status() != WL_CONNECTED) {
        ip_ = "0.0.0.0";
        rssi_ = 0;
        if (nowMs - lastWifiTryMs_ >= FP_WIFI_RETRY_MS) {
            lastWifiTryMs_ = nowMs;
            WiFi.begin(FP_WIFI_SSID, FP_WIFI_PASSWORD);
        }
    } else {
        const String currentIp = WiFi.localIP().toString();
        if (currentIp != ip_) {
            ip_ = currentIp;
        }
        rssi_ = static_cast<int>(WiFi.RSSI());
    }

    server_.handleClient();
    handleUdp(nowMs);
}
