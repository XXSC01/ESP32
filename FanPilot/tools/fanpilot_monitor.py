#!/usr/bin/env python3
"""FanPilot LAN monitor and remote control tool.

Uses only the Python 3 standard library:

    python3 fanpilot_monitor.py discover
    python3 fanpilot_monitor.py listen
    python3 fanpilot_monitor.py status 192.168.1.20
    python3 fanpilot_monitor.py watch 192.168.1.20
    python3 fanpilot_monitor.py duty 192.168.1.20 60
    python3 fanpilot_monitor.py mode 192.168.1.20 auto
    python3 fanpilot_monitor.py target 192.168.1.20 27.0

The device broadcasts status JSON to UDP 50030 and accepts commands on
UDP 50031; the HTTP API lives on port 80.
"""

from __future__ import annotations

import argparse
import csv
import json
import socket
import sys
import time
import urllib.error
import urllib.parse
import urllib.request
from datetime import datetime
from typing import Any, Dict, Optional

BROADCAST_PORT = 50030
COMMAND_PORT = 50031
HTTP_PORT = 80
DISCOVER_SECONDS = 4.0
HTTP_TIMEOUT = 3.0


def http_get(ip: str, path: str, port: int = HTTP_PORT) -> Dict[str, Any]:
    url = f"http://{ip}:{port}{path}"
    with urllib.request.urlopen(url, timeout=HTTP_TIMEOUT) as resp:  # noqa: S310
        data = resp.read().decode("utf-8", errors="replace")
    return json.loads(data)


def http_control(ip: str, params: Dict[str, str], port: int = HTTP_PORT) -> Dict[str, Any]:
    query = urllib.parse.urlencode(params)
    url = f"http://{ip}:{port}/control?{query}"
    req = urllib.request.Request(url, data=b"", method="POST")
    with urllib.request.urlopen(req, timeout=HTTP_TIMEOUT) as resp:  # noqa: S310
        data = resp.read().decode("utf-8", errors="replace")
    return json.loads(data)


def print_status(status: Dict[str, Any]) -> None:
    print(
        f"device={status.get('device')} ip={status.get('ip')} "
        f"wifi={status.get('wifi')} rssi={status.get('rssi')}dBm"
    )
    print(
        f"temp={status.get('temp_c')}C valid={status.get('temp_valid')} "
        f"target={status.get('target_c')}C mode={status.get('mode')} "
        f"duty={status.get('duty')}% rpm={status.get('rpm')} "
        f"cooling={status.get('cooling')} fault={status.get('sensor_fault')}"
    )
    uptime = int(status.get("uptime_ms", 0)) // 1000
    print(f"uptime={uptime}s")


def udp_listen(seconds: Optional[float]) -> None:
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    try:
        sock.bind(("", BROADCAST_PORT))
    except OSError as exc:
        print(f"cannot bind UDP {BROADCAST_PORT}: {exc}", file=sys.stderr)
        return
    sock.settimeout(1.0)
    deadline = None if seconds is None else time.monotonic() + seconds
    print(f"listening on UDP {BROADCAST_PORT} (Ctrl+C to stop)...")
    while deadline is None or time.monotonic() < deadline:
        try:
            payload, addr = sock.recvfrom(4096)
        except socket.timeout:
            continue
        except OSError:
            break
        text = payload.decode("utf-8", errors="replace").strip()
        try:
            status = json.loads(text)
        except json.JSONDecodeError:
            print(f"[{addr[0]}] {text}")
            continue
        print(f"[{addr[0]}] " + json.dumps(status, ensure_ascii=False, sort_keys=True))


def discover() -> None:
    found: Dict[str, Dict[str, Any]] = {}

    # Passive collection of periodic broadcasts.
    listener = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    listener.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    listener.settimeout(1.0)
    try:
        listener.bind(("", BROADCAST_PORT))
    except OSError:
        listener = None

    # Active probe: send a status request to the broadcast command port; each
    # device replies directly to this ephemeral socket.
    probe = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    probe.setsockopt(socket.SOL_SOCKET, socket.SO_BROADCAST, 1)
    probe.settimeout(1.0)
    try:
        probe.sendto(b"status", ("255.255.255.255", COMMAND_PORT))
    except OSError:
        pass

    deadline = time.monotonic() + DISCOVER_SECONDS
    sockets = [s for s in (listener, probe) if s is not None]
    while time.monotonic() < deadline:
        for sock in sockets:
            try:
                payload, addr = sock.recvfrom(4096)
            except socket.timeout:
                continue
            except OSError:
                continue
            text = payload.decode("utf-8", errors="replace").strip()
            ip = addr[0]
            try:
                status = json.loads(text)
            except json.JSONDecodeError:
                status = {"raw": text}
            if ip not in found:
                found[ip] = status
                print(f"found {ip}: " + json.dumps(status, ensure_ascii=False, sort_keys=True))

    if not found:
        print("no FanPilot device responded on the local network.")
        print("make sure the device and this host are on the same LAN and "
              "Wi-Fi credentials in include/config.h are correct.")


def watch(ip: str, interval: float, csv_path: Optional[str]) -> None:
    csv_file = None
    writer = None
    if csv_path:
        csv_file = open(csv_path, "a", newline="", encoding="utf-8")
        writer = csv.writer(csv_file)
        if csv_file.tell() == 0:
            writer.writerow([
                "time", "ip", "temp_c", "target_c", "duty", "rpm",
                "mode", "cooling", "sensor_fault", "rssi", "uptime_ms",
            ])
            csv_file.flush()

    print(f"watching {ip} every {interval:.1f}s (Ctrl+C to stop)...")
    try:
        while True:
            try:
                status = http_get(ip, "/status")
            except (urllib.error.URLError, OSError) as exc:
                print(f"{datetime.now().isoformat(timespec='seconds')} "
                      f"request failed: {exc}")
            else:
                line = (
                    f"{datetime.now().strftime('%H:%M:%S')} "
                    f"temp={status.get('temp_c')}C "
                    f"duty={status.get('duty')}% rpm={status.get('rpm')} "
                    f"mode={status.get('mode')} target={status.get('target_c')}C"
                )
                print(line)
                if writer is not None:
                    writer.writerow([
                        datetime.now().isoformat(timespec="seconds"),
                        status.get("ip", ip),
                        status.get("temp_c"),
                        status.get("target_c"),
                        status.get("duty"),
                        status.get("rpm"),
                        status.get("mode"),
                        status.get("cooling"),
                        status.get("sensor_fault"),
                        status.get("rssi"),
                        status.get("uptime_ms"),
                    ])
                    csv_file.flush()
            time.sleep(interval)
    except KeyboardInterrupt:
        print("\nstopped.")
    finally:
        if csv_file is not None:
            csv_file.close()


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description="FanPilot LAN monitor and control tool."
    )
    sub = parser.add_subparsers(dest="command")

    sub.add_parser("discover", help="discover devices via UDP broadcast")
    p_listen = sub.add_parser("listen", help="stream UDP status broadcasts")
    p_listen.add_argument("--seconds", type=float, default=None)

    p_status = sub.add_parser("status", help="read current status")
    p_status.add_argument("ip")

    p_watch = sub.add_parser("watch", help="poll status periodically")
    p_watch.add_argument("ip")
    p_watch.add_argument("--interval", type=float, default=1.0)
    p_watch.add_argument("--csv", dest="csv_path", default=None,
                         help="append samples to a CSV file")

    p_duty = sub.add_parser("duty", help="set manual duty 0..100")
    p_duty.add_argument("ip")
    p_duty.add_argument("percent", type=int)

    p_mode = sub.add_parser("mode", help="set mode: off|manual|auto")
    p_mode.add_argument("ip")
    p_mode.add_argument("mode", choices=["off", "manual", "auto"])

    p_target = sub.add_parser("target", help="set target temperature (10..45 C)")
    p_target.add_argument("ip")
    p_target.add_argument("celsius", type=float)

    return parser


def main(argv: Optional[list[str]] = None) -> int:
    parser = build_parser()
    args = parser.parse_args(argv)

    if args.command == "discover":
        discover()
        return 0
    if args.command == "listen":
        udp_listen(args.seconds)
        return 0

    if not args.command:
        parser.print_help()
        return 0

    try:
        if args.command == "status":
            print_status(http_get(args.ip, "/status"))
        elif args.command == "watch":
            watch(args.ip, args.interval, args.csv_path)
        elif args.command == "duty":
            if not 0 <= args.percent <= 100:
                parser.error("duty must be between 0 and 100")
            print_status(http_control(args.ip, {"duty": str(args.percent)}))
        elif args.command == "mode":
            print_status(http_control(args.ip, {"mode": args.mode}))
        elif args.command == "target":
            if not 10.0 <= args.celsius <= 45.0:
                parser.error("target temperature must be between 10 and 45 C")
            print_status(http_control(args.ip, {"target": str(args.celsius)}))
    except (urllib.error.URLError, OSError, json.JSONDecodeError) as exc:
        print(f"communication error: {exc}", file=sys.stderr)
        return 1

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
