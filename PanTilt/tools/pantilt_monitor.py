#!/usr/bin/env python3
"""PanTilt serial monitor.

Reads one JSON telemetry object per line from the ESP32 and prints yaw/pitch
target and current angles. Usage:

    python3 pantilt_monitor.py --port /dev/ttyUSB0 --baud 115200
"""

import argparse
import json
import sys

try:
    import serial
except ImportError:
    serial = None


def main() -> int:
    parser = argparse.ArgumentParser(description="Monitor PanTilt servo angles")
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
        csv_file.write("uptime_ms,target_yaw,target_pitch,current_yaw,current_pitch,state\n")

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

            print(
                f"yaw target={data['target_yaw']:3d} current={data['current_yaw']:3d}  "
                f"pitch target={data['target_pitch']:3d} current={data['current_pitch']:3d}  "
                f"state={data['state']}"
            )

            if csv_file:
                csv_file.write(
                    f"{data['uptime_ms']},{data['target_yaw']},{data['target_pitch']},"
                    f"{data['current_yaw']},{data['current_pitch']},{data['state']}\n"
                )
                csv_file.flush()

    if csv_file:
        csv_file.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
