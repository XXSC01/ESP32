#!/usr/bin/env python3
"""DeskPulse CSV report generator.

Reads a CSV log produced by serial_monitor.py and prints summary statistics:
count, average/min/max temperature, humidity, light, and most frequent level.

Usage:
    python3 report.py --input deskpulse.csv
"""

import argparse
import csv
import math
import statistics
from collections import Counter

LEVEL_TEXT = {0: "COMFORT", 1: "MINOR_OFF", 2: "MAJOR_OFF", 3: "FOCUS"}


def load(path: str):
    rows = []
    with open(path, newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for raw_row in reader:
            try:
                row = {key: (value or "").strip() for key, value in raw_row.items()}
                temp = float(row["temp_c"])
                hum = float(row["humidity"])
                lux = float(row["light_lux"])
                # Firmware emits "nan" for failed sensors; drop those samples
                # so averages/min/max are not poisoned by NaN.
                if math.isnan(temp) or math.isnan(hum) or math.isnan(lux):
                    continue
                rows.append({
                    "temp_c": temp,
                    "humidity": hum,
                    "light_lux": lux,
                    "level": int(row["level"]),
                    "focus": int(row["focus"]),
                })
            except (ValueError, KeyError):
                continue
    return rows


def stats(values):
    if not values:
        return None
    return {
        "avg": statistics.fmean(values),
        "min": min(values),
        "max": max(values),
    }


def main():
    parser = argparse.ArgumentParser(description="Summarize DeskPulse CSV log")
    parser.add_argument("--input", required=True, help="CSV log from serial_monitor.py")
    args = parser.parse_args()

    rows = load(args.input)
    if not rows:
        print("No valid readings in log.")
        return

    temp = [r["temp_c"] for r in rows]
    hum = [r["humidity"] for r in rows]
    lux = [r["light_lux"] for r in rows]
    levels = Counter(r["level"] for r in rows)
    focus_count = sum(r["focus"] for r in rows)

    print(f"Readings: {len(rows)}")
    for label, vals in (("Temperature C", temp), ("Humidity %", hum), ("Light lx", lux)):
        s = stats(vals)
        if s:
            print(f"{label:15s} avg={s['avg']:6.1f}  min={s['min']:6.1f}  max={s['max']:6.1f}")

    print("Level distribution:")
    for level, count in levels.most_common():
        print(f"  {LEVEL_TEXT.get(level, level):9s} {count}")
    print(f"Focus mode samples: {focus_count}")


if __name__ == "__main__":
    main()
