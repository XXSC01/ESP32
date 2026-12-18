#!/usr/bin/env python3
"""RelayPulse local serial monitor.

Reads the serial console; optional CSV logging captures timestamped lines.

Usage:
    python3 relay_monitor.py --port /dev/ttyUSB0 --baud 115200
    python3 relay_monitor.py --port COM5 --baud 115200 --log relaypulse.csv
"""

import argparse
import csv
from datetime import datetime

try:
    import serial  # pyserial
except ImportError:
    raise SystemExit("Missing dependency: pip install pyserial")


def main():
    parser = argparse.ArgumentParser(description="RelayPulse serial monitor")
    parser.add_argument("--port", required=True)
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--log", help="optional CSV log path")
    args = parser.parse_args()

    out_file = None
    writer = None
    if args.log:
        out_file = open(args.log, newline="", encoding="utf-8", mode="a")
        writer = csv.writer(out_file)
        if out_file.tell() == 0:
            writer.writerow(["timestamp", "line"])

    with serial.Serial(args.port, args.baud, timeout=1) as ser:
        while True:
            line = ser.readline().decode("utf-8", errors="replace").strip()
            if not line:
                continue
            print(line)
            if writer:
                writer.writerow([datetime.now().isoformat(timespec="seconds"), line])
                out_file.flush()


if __name__ == "__main__":
    main()
