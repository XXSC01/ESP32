#!/usr/bin/env python3
"""StepStage serial monitor.

Reads one JSON telemetry object per line from the ESP32 and prints the
current position, target, motion direction and limit-switch state.

Usage:

    python3 stepstage_monitor.py --port /dev/ttyUSB0 --baud 115200
    python3 stepstage_monitor.py --port /dev/ttyUSB0 --log stepstage.csv
"""

import argparse
import json
import sys

try:
    import serial
except ImportError:
    serial = None

CSV_COLUMNS = [
    "uptime_ms",
    "position",
    "target",
    "moving",
    "direction",
    "home_hit",
    "far_hit",
    "fault",
    "homing",
    "steps_moved",
    "led",
]


def main() -> int:
    parser = argparse.ArgumentParser(description="Monitor StepStage stepper stage")
    parser.add_argument("--port", required=True, help="Serial device, e.g. /dev/ttyUSB0")
    parser.add_argument("--baud", type=int, default=115200, help="Serial baud rate")
    parser.add_argument("--log", help="Optional CSV log file path")
    args = parser.parse_args()

    if serial is None:
        print("pyserial is required: pip install pyserial", file=sys.stderr)
        return 1

    csv_file = None
    if args.log:
        csv_file = open(args.log, "w", encoding="utf-8")
        csv_file.write(",".join(CSV_COLUMNS) + "\n")

    try:
        with serial.Serial(args.port, args.baud, timeout=1) as ser:
            print(f"Monitoring {args.port} at {args.baud} baud. Press Ctrl+C to stop.")
            while True:
                line = ser.readline().decode("utf-8", errors="replace").strip()
                if not line:
                    continue
                try:
                    data = json.loads(line)
                except json.JSONDecodeError:
                    continue

                moving = "MOV" if data.get("moving") else "IDLE"
                limits = f"H{'1' if data.get('home_hit') else '0'}/F{'1' if data.get('far_hit') else '0'}"
                fault = "FAULT" if data.get("fault") else "ok"
                print(
                    f"pos={data['position']:5d} target={data['target']:5d} "
                    f"{moving:4s} dir={data['direction']:8s} {limits} {fault:5s} "
                    f"steps={data['steps_moved']}"
                )

                if csv_file:
                    row = [str(data.get(col, "")) for col in CSV_COLUMNS]
                    csv_file.write(",".join(row) + "\n")
                    csv_file.flush()
    except KeyboardInterrupt:
        pass
    finally:
        if csv_file:
            csv_file.close()

    return 0


if __name__ == "__main__":
    sys.exit(main())
