#!/usr/bin/env python3
"""ParcelScale 串口监控脚本。

解析固件输出的 JSON 遥测行，实时显示重量/稳定/过载状态，并把数据落地为 CSV；
同时支持在终端直接下发命令（去皮、标定、切换单位、重置）。

用法:
    pip install -r tools/requirements.txt
    python3 tools/parcelscale_monitor.py --port /dev/ttyUSB0
    python3 tools/parcelscale_monitor.py --port COM3 --out parcel.csv
    python3 tools/parcelscale_monitor.py --port /dev/ttyUSB0 --cal 1000

交互命令（运行中直接输入后回车）:
    tare        去皮
    cal <克>    用已知质量标定，例如: cal 1000
    unit g|kg   切换显示单位
    reset       清除标定与去皮
    quit        退出
"""

import argparse
import csv
import json
import select
import sys
import time

try:
    import serial
except ImportError:  # pragma: no cover - 依赖缺失提示
    print("pyserial 未安装：请先执行 pip install -r tools/requirements.txt",
          file=sys.stderr)
    sys.exit(1)

CSV_FIELDS = [
    "uptime_ms", "raw", "weight_g", "smooth_g",
    "calibrated", "stable", "overload", "sensor_ok", "unit",
]


def send_command(ser, text):
    text = text.strip()
    if not text:
        return
    ser.write((text + "\n").encode("utf-8"))
    ser.flush()


def main():
    parser = argparse.ArgumentParser(description="ParcelScale serial monitor")
    parser.add_argument("--port", default="/dev/ttyUSB0", help="串口设备路径")
    parser.add_argument("--baud", type=int, default=115200, help="波特率")
    parser.add_argument("--out", default="parcelscale.csv", help="CSV 输出路径")
    parser.add_argument("--tare", action="store_true", help="连接后先执行一次去皮")
    parser.add_argument("--cal", type=float, default=None,
                        help="连接后用指定克数标定（需已放好标准砝码）")
    parser.add_argument("--unit", choices=["g", "kg"], default=None,
                        help="连接后设置单位")
    args = parser.parse_args()

    try:
        ser = serial.Serial(args.port, args.baud, timeout=0.2)
    except serial.SerialException as exc:
        print(f"无法打开串口 {args.port}: {exc}", file=sys.stderr)
        sys.exit(2)

    # 等待固件就绪，避免首条命令早于串口初始化。
    time.sleep(0.5)
    if args.tare:
        send_command(ser, "tare")
    if args.cal is not None:
        send_command(ser, f"cal {args.cal:g}")
    if args.unit:
        send_command(ser, f"unit {args.unit}")

    csv_file = open(args.out, "a", newline="", encoding="utf-8")
    writer = csv.DictWriter(csv_file, fieldnames=CSV_FIELDS)
    if csv_file.tell() == 0:
        writer.writeheader()
        csv_file.flush()

    print("ParcelScale 监控已启动；输入 tare / cal <g> / unit g|kg / reset 可下发命令，Ctrl+C 退出。")
    last_line_len = 0

    try:
        while True:
            # 非阻塞检查键盘输入。
            readable, _, _ = select.select([sys.stdin], [], [], 0)
            if readable:
                line = sys.stdin.readline()
                if line.strip().lower() in ("quit", "exit"):
                    break
                send_command(ser, line)

            raw = ser.readline()
            if not raw:
                continue

            text = raw.decode("utf-8", errors="replace").strip()
            if not text:
                continue

            # 非 JSON 行（ACK/日志）原样打印。
            if not text.startswith("{"):
                print(text)
                continue

            try:
                data = json.loads(text)
            except json.JSONDecodeError:
                print(text)
                continue

            writer.writerow({k: data.get(k, "") for k in CSV_FIELDS})
            csv_file.flush()

            weight = data.get("weight_g")
            unit = data.get("unit", "g")
            stable = "STABLE" if data.get("stable") else "..."
            overload = " OVERLOAD!" if data.get("overload") else ""
            sensor = "" if data.get("sensor_ok") else " SENSOR-FAULT"
            cal = "" if data.get("calibrated") else " UNCALIBRATED"

            if weight is None:
                status = f"raw={data.get('raw')} {stable}{cal}{sensor}{overload}"
            else:
                shown = weight if unit == "g" else weight / 1000.0
                fmt = f"{shown:8.2f}" if unit == "g" else f"{shown:7.3f}"
                status = f"{fmt} {unit}  {stable}{overload}{sensor}"

            # 用回车覆盖同一行，避免持续刷屏。
            pad = max(0, last_line_len - len(status))
            sys.stdout.write("\r" + status + " " * pad)
            sys.stdout.flush()
            last_line_len = len(status)
    except KeyboardInterrupt:
        print("\n已退出。")
    finally:
        csv_file.close()
        ser.close()
