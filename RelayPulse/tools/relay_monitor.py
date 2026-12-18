#!/usr/bin/env python3
"""RelayPulse serial monitor: parse CSV telemetry and optionally log to CSV."""

import argparse
import csv
import sys
from datetime import datetime

def main():
    parser = argparse.ArgumentParser(description="Monitor RelayPulse serial output.")
    parser.add_argument("port", help="Serial port, e.g. /dev/ttyUSB0 or COM3")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--csv", help="Write telemetry to this CSV file")
    args = parser.parse_args()

    try:
        import serial
    except ImportError:
        print("Install pyserial: pip install -r tools/requirements.txt", file=sys.stderr)
        return 1

    out = None
    writer = None
    if args.csv:
        out = open(args.csv, "w", newline="", encoding="utf-8")
        writer = csv.writer(out)
        writer.writerow(["timestamp", "channel", "state", "output_on", "cycles"])

    with serial.Serial(args.port, args.baud, timeout=1) as ser:
        for line in ser:
            line = line.decode(errors="replace").strip()
            if not line.startswith("RELAY,"):
                continue
            parts = line.split(",")
            if len(parts) < 5:
                continue
            _tag, channel, state, output, cycles = parts[:5]
            row = [datetime.now().isoformat(), channel, state, output == "1", cycles]
            print(row)
            if writer:
                writer.writerow(row)

    if out:
        out.close()
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
