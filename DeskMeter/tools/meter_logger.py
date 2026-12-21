#!/usr/bin/env python3
"""DeskMeter UDP telemetry logger.

Listens on the LAN for DeskMeter JSON packets and appends the readings to a
CSV file. Standard library only.

Usage:
    python meter_logger.py --out meter.csv
    python meter_logger.py --out meter.csv --port 50010
"""

import argparse
import csv
import json
import socket
import sys
from datetime import datetime

FIELDS = ("timestamp", "device", "ip", "temp_c", "light_pct", "fault")


def main():
    parser = argparse.ArgumentParser(description="DeskMeter telemetry logger")
    parser.add_argument("--out", default="meter.csv", help="CSV output path")
    parser.add_argument("--port", type=int, default=50010)
    args = parser.parse_args()

    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    sock.bind(("", args.port))

    new_file = False
    try:
        with open(args.out, "r", newline="", encoding="utf-8") as fh:
            new_file = fh.readline() == ""
    except FileNotFoundError:
        new_file = True

    with open(args.out, "a", newline="", encoding="utf-8") as fh:
        writer = csv.DictWriter(fh, fieldnames=FIELDS)
        if new_file:
            writer.writeheader()

        print(f"Logging DeskMeter telemetry to {args.out} (UDP {args.port})...")
        while True:
            data, addr = sock.recvfrom(1024)
            try:
                payload = json.loads(data.decode("utf-8"))
            except (ValueError, UnicodeDecodeError):
                continue
            row = {
                "timestamp": datetime.now().isoformat(timespec="seconds"),
                "device": payload.get("device", ""),
                "ip": payload.get("ip", ""),
                "temp_c": payload.get("temp_c", ""),
                "light_pct": payload.get("light_pct", ""),
                "fault": payload.get("fault", ""),
            }
            writer.writerow(row)
            fh.flush()
            print(f"[{addr[0]}] T={row['temp_c']}C light={row['light_pct']}%")


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        sys.exit(0)
