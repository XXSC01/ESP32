#!/usr/bin/env python3
"""RangeDesk 串口 JSON 遥测监控脚本：解析固件输出的 JSON 行并落地为 CSV。

用法:
    pip install -r tools/requirements.txt
    python3 tools/range_monitor.py --port /dev/ttyUSB0
    python3 tools/range_monitor.py --port /dev/ttyUSB0 --out rangedesk.csv --baud 115200
"""

import argparse
import csv
import json
import sys

try:
    import serial
except ImportError:
    print("pyserial 未安装：请先执行 pip install -r tools/requirements.txt", file=sys.stderr)
    sys.exit(1)

CSV_FIELDS = [
    "uptime_ms", "distance_cm", "ema_cm", "min_cm",
    "max_cm", "alarm", "fault", "samples",
]


def main() -> None:
    parser = argparse.ArgumentParser(description="RangeDesk serial telemetry -> CSV logger")
    parser.add_argument("--port", default="/dev/ttyUSB0", help="串口设备路径")
    parser.add_argument("--baud", type=int, default=115200, help="波特率")
    parser.add_argument("--out", default="rangedesk.csv", help="输出 CSV 文件路径")
    args = parser.parse_args()

    ser = serial.Serial(args.port, args.baud, timeout=1)
    csv_file = open(args.out, "a", newline="", encoding="utf-8")
    writer = csv.DictWriter(csv_file, fieldnames=CSV_FIELDS)

    if csv_file.tell() == 0:
        writer.writeheader()

    try:
        while True:
            line = ser.readline().decode("utf-8", errors="replace").strip()
            if not line or not line.startswith("{"):
                continue
            try:
                data = json.loads(line)
            except json.JSONDecodeError:
                continue
            row = {key: data.get(key, "") for key in CSV_FIELDS}
            writer.writerow(row)
            csv_file.flush()
    except KeyboardInterrupt:
        pass
    finally:
        csv_file.close()
        ser.close()


if __name__ == "__main__":
    main()
