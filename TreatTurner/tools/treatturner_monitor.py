#!/usr/bin/env python3
"""TreatTurner 串口监控与命令行工具。

解析固件周期输出的 JSON 遥测，显示舵机状态、出料次数和角度，并把数据
追加到 CSV；交互模式下可以直接下发串口命令。

用法:
    python3 tools/treatturner_monitor.py --port /dev/ttyUSB0
    python3 tools/treatturner_monitor.py --port COM3 --dispense
    python3 tools/treatturner_monitor.py --port /dev/ttyUSB0 --out feed.csv

交互命令:
    dispense            触发一次出料
    status              立即请求一次状态
    home <角度>         设置复位角度，例如 home 12
    open <角度>         设置出料角度，例如 open 78
    angles <home> <open>
    count reset         清零出料计数
    quit                退出
"""

import argparse
import csv
import json
import sys
import threading
import time

try:
    import serial
except ImportError:  # pragma: no cover
    print("缺少 pyserial，请先执行: pip install -r tools/requirements.txt",
          file=sys.stderr)
    sys.exit(1)

CSV_FIELDS = [
    "uptime_ms",
    "state",
    "angle",
    "count",
    "home_angle",
    "dispense_angle",
    "busy",
]


def send_command(ser, text):
    text = text.strip()
    if not text:
        return
    ser.write((text + "\n").encode("utf-8"))
    ser.flush()


class ReaderThread(threading.Thread):
    def __init__(self, ser, csv_writer, csv_file):
        super().__init__(daemon=True)
        self.ser = ser
        self.csv_writer = csv_writer
        self.csv_file = csv_file
        self.stop_event = threading.Event()
        self.last_status_len = 0

    def stop(self):
        self.stop_event.set()

    def run(self):
        while not self.stop_event.is_set():
            try:
                raw = self.ser.readline()
            except serial.SerialException as exc:
                print(f"\n串口读取失败: {exc}", file=sys.stderr)
                self.stop_event.set()
                break

            if not raw:
                continue

            text = raw.decode("utf-8", errors="replace").strip()
            if not text:
                continue

            if not text.startswith("{"):
                print(text)
                continue

            try:
                data = json.loads(text)
            except json.JSONDecodeError:
                print(text)
                continue

            self.csv_writer.writerow({k: data.get(k, "") for k in CSV_FIELDS})
            self.csv_file.flush()

            angle = data.get("angle")
            count = data.get("count")
            state = data.get("state", "unknown")
            busy = "BUSY" if data.get("busy") else "IDLE"
            status = (
                f"state={state:<8} {busy} "
                f"angle={angle if angle is not None else '--':>5}° "
                f"count={count if count is not None else '--'}"
            )
            padding = max(0, self.last_status_len - len(status))
            sys.stdout.write("\r" + status + " " * padding)
            sys.stdout.flush()
            self.last_status_len = len(status)


def main():
    parser = argparse.ArgumentParser(description="TreatTurner serial monitor")
    parser.add_argument("--port", default="/dev/ttyUSB0", help="串口设备路径")
    parser.add_argument("--baud", type=int, default=115200, help="波特率")
    parser.add_argument("--out", default="treatturner.csv", help="CSV 输出路径")
    parser.add_argument("--dispense", action="store_true",
                        help="连接后立即触发一次出料")
    parser.add_argument("--status", action="store_true",
                        help="连接后立即查询状态")
    args = parser.parse_args()

    try:
        ser = serial.Serial(args.port, args.baud, timeout=0.2)
    except serial.SerialException as exc:
        print(f"无法打开串口 {args.port}: {exc}", file=sys.stderr)
        return 2

    time.sleep(0.4)

    if args.dispense:
        send_command(ser, "DISPENSE")
    if args.status:
        send_command(ser, "STATUS")

    csv_file = open(args.out, "a", newline="", encoding="utf-8")
    writer = csv.DictWriter(csv_file, fieldnames=CSV_FIELDS)
    if csv_file.tell() == 0:
        writer.writeheader()
        csv_file.flush()

    reader = ReaderThread(ser, writer, csv_file)
    reader.start()

    print("TreatTurner 监控已启动；输入 dispense/status/home/open/angles/count reset 可下发命令，Ctrl+C 退出。")

    try:
        while True:
            line = sys.stdin.readline()
            if not line:
                break
            command = line.strip()
            if command.lower() in ("quit", "exit"):
                break
            send_command(ser, command)
    except KeyboardInterrupt:
        print("\n已退出。")
    finally:
        reader.stop()
        reader.join(timeout=1.0)
        csv_file.close()
        ser.close()

    return 0


if __name__ == "__main__":
    sys.exit(main())
