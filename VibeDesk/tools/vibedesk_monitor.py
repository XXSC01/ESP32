#!/usr/bin/env python3
"""VibeDesk serial monitor.

Reads JSON telemetry lines from the ESP32 over USB serial, prints them and
optionally appends the readings to a CSV log. Standard library plus pyserial.

Usage:
    python3 vibedesk_monitor.py --port /dev/ttyUSB0 --baud 115200
    python3 vibedesk_monitor.py --port COM5 --log vibedesk.csv
"""

import argparse
import csv
import json
import sys
from datetime import datetime

try:
    import serial  # pyserial
except ImportError:
    raise SystemExit("Missing dependency: pip install pyserial")

FIELDS = ("uptime_ms", "rms_g", "tilt_deg", "roll_deg", "pitch_deg",
          "vib_thr", "tilt_thr", "alarm", "muted", "fault")


def main():
    parser = argparse.ArgumentParser(description="VibeDesk serial monitor")
    parser.add_argument("--port", required=True, help="USB serial port")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--log", help="optional CSV log path")
    args = parser.parse_args()

    out_file = None
    writer = None
    if args.log:
        out_file = open(args.log, newline="", encoding="utf-8", mode="a")
        writer = csv.writer(out_file)
        if out_file.tell() == 0:
            writer.writerow(["timestamp", *FIELDS])

    with serial.Serial(args.port, args.baud, timeout=1) as ser:
        while True:
            line = ser.readline().decode("utf-8", errors="replace").strip()
            if not line:
                continue
            print(line)
            if writer:
                try:
                    payload = json.loads(line)
                except ValueError:
                    continue
                row = [datetime.now().isoformat(timespec="seconds")]
                row += [payload.get(field, "") for field in FIELDS]
                writer.writerow(row)
                out_file.flush()


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        sys.exit(0)
