# PresenceDesk

Offline local occupancy panel for an ESP32: a PIR motion sensor detects
whether a person is present at the desk, an SSD1306 OLED shows the current
state and dwell time, and accumulated presence events and dwell time are
kept in NVS across power cycles. The status LED reports the state locally;
everything runs standalone with no network connection.

## Features

- PIR digital input with level debouncing and a leave-hold window so brief
  sensor drop-outs do not end a session early.
- Presence state machine: `PRESENT` / `AWAY`, current session dwell time,
  presence event count, accumulated dwell across all sessions.
- Two OLED pages, auto-cycling every 5 s:
  - Page 1: state, current dwell `MM:SS`, dwell level bar.
  - Page 2: event count, total dwell `HH:MM:SS`, NVS persistence note.
- RGB status LED: green while present, blue while away; white flash on
  counter reset.
- Push button: short press cycles the OLED page; long press clears the
  accumulated counters.
- NVS persistence: event count and total dwell survive reboot.
- Serial CSV telemetry for the Python monitor tool.

## Scope boundary

This project deliberately implements local sensing and display only. It does
**not** use WiFi, MQTT, motors, servos, ultrasonic ranging, an IMU, or
temperature / light-level acquisition.

## Wiring

| Signal            | ESP32 pin | Notes                                   |
|-------------------|-----------|-----------------------------------------|
| PIR OUT           | GPIO 14   | Digital HIGH on motion detected         |
| PIR VCC / GND     | 3.3 V / GND | Module supply                         |
| Button            | GPIO 12   | Other side to GND; internal pull-up    |
| LED Red           | GPIO 25   | Common cathode, with resistor           |
| LED Green         | GPIO 26   | Common cathode, with resistor           |
| LED Blue          | GPIO 27   | Common cathode, with resistor           |
| OLED SDA          | GPIO 21   | SSD1306 I2C                             |
| OLED SCL          | GPIO 22   | SSD1306 I2C, address `0x3C`            |
| OLED VCC / GND    | 3.3 V / GND | Panel supply                         |

## Repository layout

```
PresenceDesk/
├── include/
│   ├── config.h               # Pins, timing, NVS keys
│   ├── pir_sensor.h           # Debounced PIR input
│   ├── occupancy_tracker.h   # State machine + counters + NVS
│   ├── button.h               # Debounced short / long press button
│   ├── rgb_indicator.h       # RGB status LED
│   ├── oled_panel.h           # SSD1306 driver and panel rendering
│   └── logger.h               # Serial CSV logger
├── src/
│   ├── main.cpp
│   ├── pir_sensor.cpp
│   ├── occupancy_tracker.cpp
│   ├── button.cpp
│   ├── rgb_indicator.cpp
│   ├── oled_panel.cpp
│   └── logger.cpp
├── tools/
│   ├── presence_monitor.py    # Serial CSV monitor, optional CSV logging
│   └── requirements.txt
├── platformio.ini
├── README.md
└── .gitignore
```

## Build and flash

```bash
pio run                 # compile firmware
pio run -t upload       # flash to the board
pio device monitor      # serial console at 115200 baud
```

## Serial monitor tool

```bash
pip install -r tools/requirements.txt
python3 tools/presence_monitor.py --port /dev/ttyUSB0
python3 tools/presence_monitor.py --port /dev/ttyUSB0 --log presence.csv
```

CSV columns: `uptime_ms,state,dwell_s,events,total_dwell_s`.

## Notes

- Firmware uses the Arduino framework under PlatformIO; no external graphics
  or sensor libraries are linked.
- The `.pio/` build cache is excluded from version control.
- License: MIT (see the repository root `LICENSE`).
