#!/usr/bin/env python3
"""SoundScope serial monitor.

Reads one JSON telemetry line per interval from the ESP32, prints a compact
table to the console, and optionally appends the readings to a CSV file.

Usage:
    python3 tools/soundscope_monitor.py --port /dev/ttyUSB0
    python3 tools/soundscope_monitor.py --port /dev/ttyUSB0 --log soundscope.csv
"""

import argparse
import csv
import json
import sys
import time

try:
    import serial  # pylint: disable=import-error
except ImportError:
    print("pyserial is required: pip install -r tools/requirements.txt",
          file=sys.stderr)
    raise

CSV_FIELDS = ["uptime_ms", "level", "peak", "avg", "alarm", "fault", "windows"]


def format_row(record):
    return (
        f"uptime={record.get('uptime_ms', '-'):>8}  "
        f"level={record.get('level', '-'):>5}%  "
        f"peak={record.get('peak', '-'):>5}%  "
        f"avg={record.get('avg', '-'):>5}%  "
        f"alarm={record.get('alarm', '-')}  "
        f"fault={record.get('fault', '-')}  "
        f"windows={record.get('windows', '-')}"
    )


def main():
    parser = argparse.ArgumentParser(description="SoundScope serial monitor")
    parser.add_argument("--port", required=True, help="Serial device path")
    parser.add_argument("--baud", type=int, default=115200, help="Baud rate")
    parser.add_argument("--log", help="Optional CSV output file")
    args = parser.parse_args()

    csv_file = None
    writer = None
    if args.log:
        csv_file = open(args.log, "a", newline="", encoding="utf-8")
        writer = csv.DictWriter(csv_file, fieldnames=CSV_FIELDS)
        if csv_file.tell() == 0:
            writer.writeheader()

    ser = serial.Serial(args.port, args.baud, timeout=1)
    print(f"Connected to {args.port} @ {args.baud} baud. Ctrl-C to stop.")

    try:
        while True:
            line = ser.readline().decode("utf-8", errors="replace").strip()
            if not line:
                continue
            try:
                record = json.loads(line)
            except json.JSONDecodeError:
                continue

            print(format_row(record))
            if writer is not None:
                writer.writerow({key: record.get(key, "") for key in CSV_FIELDS})
                csv_file.flush()
            time.sleep(0)
    except KeyboardInterrupt:
        print("\nStopped.")
    finally:
        ser.close()
        if csv_file is not None:
            csv_file.close()


if __name__ == "__main__":
    main()
