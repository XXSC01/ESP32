#!/usr/bin/env python3
"""DeskPulse serial monitor.

Reads CSV lines published by the ESP32 firmware:
    temp_c, humidity, light_lux, level, focus

level: 0=Comfort, 1=MinorOff, 2=MajorOff, 3=FocusMode

Usage:
    python3 serial_monitor.py --port /dev/ttyUSB0 --baud 115200
    python3 serial_monitor.py --port COM5 --baud 115200

Optional:
    --log deskpulse.csv   append readings to a CSV file
"""

import argparse
import csv
import os
import sys
from datetime import datetime

try:
    import serial  # pyserial
except ImportError:
    sys.stderr.write("Missing dependency: pip install pyserial\n")
    raise

LEVEL_TEXT = {0: "COMFORT", 1: "MINOR_OFF", 2: "MAJOR_OFF", 3: "FOCUS"}


def parse_line(line: str):
    parts = [p.strip() for p in line.strip().split(",")]
    if len(parts) != 5:
        return None
    try:
        temp, hum, lux, level, focus = parts
        return {
            "time": datetime.now().isoformat(timespec="seconds"),
            "temp_c": float(temp),
            "humidity": float(hum),
            "light_lux": float(lux),
            "level": int(level),
            "focus": int(focus),
        }
    except ValueError:
        return None


def main():
    parser = argparse.ArgumentParser(description="DeskPulse ESP32 serial monitor")
    parser.add_argument("--port", required=True, help="Serial port, e.g. /dev/ttyUSB0 or COM5")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--log", help="Optional CSV file to append readings")
    args = parser.parse_args()

    out_file = None
    if args.log:
        # Only write the header when the log is new or empty, so appending
        # across runs does not insert duplicate header rows.
        need_header = not os.path.exists(args.log) or os.path.getsize(args.log) == 0
        out_file = open(args.log, "a", newline="", encoding="utf-8")
        writer = csv.writer(out_file)
        if need_header:
            writer.writerow(["time", "temp_c", "humidity", "light_lux", "level", "focus"])

    with serial.Serial(args.port, args.baud, timeout=1) as ser:
        print(f"Listening on {args.port} @ {args.baud} ... (Ctrl+C to stop)")
        try:
            while True:
                raw = ser.readline().decode("utf-8", errors="replace").strip()
                if not raw:
                    continue
                row = parse_line(raw)
                if row is None:
                    continue
                tag = LEVEL_TEXT.get(row["level"], "UNKNOWN")
                mode = "FOCUS" if row["focus"] else "AUTO"
                print(
                    f"[{row['time']}] {mode:5s} {tag:9s} "
                    f"T={row['temp_c']:5.1f}C  H={row['humidity']:5.1f}%  "
                    f"L={row['light_lux']:7.1f}lx"
                )
                if out_file:
                    writer.writerow([
                        row["time"], row["temp_c"], row["humidity"],
                        row["light_lux"], row["level"], row["focus"],
                    ])
                    out_file.flush()
        except KeyboardInterrupt:
            print("\nStopped.")
        finally:
            if out_file:
                out_file.close()


if __name__ == "__main__":
    main()
