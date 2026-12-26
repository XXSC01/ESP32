#!/usr/bin/env python3
"""PresenceDesk serial monitor.

Reads CSV telemetry rows from the ESP32 and prints the presence state,
current dwell time, presence event count and accumulated dwell. An optional
log file keeps a plain CSV copy of the captured rows.

Usage:

    python3 presence_monitor.py --port /dev/ttyUSB0 --baud 115200
    python3 presence_monitor.py --port /dev/ttyUSB0 --log presence.csv
"""

import argparse
import csv
import sys

try:
    import serial
except ImportError:
    serial = None

FIELDS = ["uptime_ms", "state", "dwell_s", "events", "total_dwell_s"]


def parse_row(line):
    parts = line.strip().split(",")
    if len(parts) != len(FIELDS):
        return None
    if parts[0] == FIELDS[0]:
        return None  # repeated firmware header row
    try:
        uptime = int(parts[0])
        dwell = int(parts[2])
        events = int(parts[3])
        total = int(parts[4])
    except ValueError:
        return None
    return {
        "uptime_ms": uptime,
        "state": parts[1],
        "dwell_s": dwell,
        "events": events,
        "total_dwell_s": total,
    }


def format_clock(seconds, with_hours):
    h, rem = divmod(seconds, 3600)
    m, s = divmod(rem, 60)
    if with_hours:
        return f"{h:02d}:{m:02d}:{s:02d}"
    return f"{m:02d}:{s:02d}"


def main() -> int:
    parser = argparse.ArgumentParser(description="Monitor PresenceDesk occupancy telemetry")
    parser.add_argument("--port", required=True, help="Serial device, e.g. /dev/ttyUSB0")
    parser.add_argument("--baud", type=int, default=115200, help="Serial baud rate")
    parser.add_argument("--log", help="Optional CSV file to store captured rows")
    args = parser.parse_args()

    if serial is None:
        print("pyserial is required: pip install pyserial", file=sys.stderr)
        return 1

    log_file = None
    writer = None
    if args.log:
        log_file = open(args.log, "w", newline="", encoding="utf-8")
        writer = csv.writer(log_file)
        writer.writerow(FIELDS)

    try:
        with serial.Serial(args.port, args.baud, timeout=1) as ser:
            print(f"Monitoring {args.port} at {args.baud} baud. Press Ctrl+C to stop.")
            while True:
                line = ser.readline().decode("utf-8", errors="replace")
                row = parse_row(line)
                if row is None:
                    continue

                if writer is not None:
                    writer.writerow([row[f] for f in FIELDS])
                    log_file.flush()

                dwell = format_clock(row["dwell_s"], False)
                total = format_clock(row["total_dwell_s"], True)
                print(
                    f"[{row['uptime_ms']:>10} ms] {row['state']:<8} "
                    f"dwell={dwell}  events={row['events']:>4}  total={total}"
                )
    except KeyboardInterrupt:
        pass
    finally:
        if log_file is not None:
            log_file.close()

    return 0


if __name__ == "__main__":
    sys.exit(main())
