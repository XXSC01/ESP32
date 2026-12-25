#!/usr/bin/env python3
"""DeskClaw serial monitor.

Reads CSV telemetry rows from the ESP32 and prints the grip state, grip and
wrist angles, and whether the servos are still moving. An optional log file
keeps a plain CSV copy of the captured rows.

Usage:

    python3 deskclaw_monitor.py --port /dev/ttyUSB0 --baud 115200
    python3 deskclaw_monitor.py --port /dev/ttyUSB0 --log deskclaw.csv
"""

import argparse
import csv
import sys

try:
    import serial
except ImportError:
    serial = None

FIELDS = ["uptime_ms", "event", "grip_state", "grip_angle", "wrist_angle", "moving"]


def parse_row(line):
    parts = line.split(",")
    if len(parts) != len(FIELDS):
        return None
    if parts[0] == FIELDS[0]:
        return None  # repeated firmware header row
    try:
        uptime = int(parts[0])
        grip_angle = int(parts[3])
        wrist_angle = int(parts[4])
        moving = int(parts[5])
    except ValueError:
        return None
    return {
        "uptime_ms": uptime,
        "event": parts[1],
        "grip_state": parts[2],
        "grip_angle": grip_angle,
        "wrist_angle": wrist_angle,
        "moving": moving,
    }


def main() -> int:
    parser = argparse.ArgumentParser(description="Monitor DeskClaw gripper telemetry")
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
                line = ser.readline().decode("utf-8", errors="replace").strip()
                if not line:
                    continue
                row = parse_row(line)
                if row is None:
                    continue

                if writer is not None:
                    writer.writerow([row[f] for f in FIELDS])

                moving_text = "yes" if row["moving"] else "no"
                print(
                    f"[{row['uptime_ms']:>8} ms] {row['event']:<10} "
                    f"{row['grip_state']:<4} grip={row['grip_angle']:>3} "
                    f"wrist={row['wrist_angle']:>3} moving={moving_text}"
                )
    except KeyboardInterrupt:
        print("\nStopped.")
    finally:
        if log_file is not None:
            log_file.close()

    return 0


if __name__ == "__main__":
    sys.exit(main())
