#!/usr/bin/env python3
"""NetGate LAN monitor.

Discovers NetGate relay gates through UDP broadcasts, reads their channel
status over HTTP, and sends remote on / off / toggle / all-off commands.

Usage examples:
    python netgate_monitor.py discover
    python netgate_monitor.py listen
    python netgate_monitor.py status 192.168.1.20
    python netgate_monitor.py on 192.168.1.20 0
    python netgate_monitor.py on 192.168.1.20 1 --seconds 60
    python netgate_monitor.py off 192.168.1.20 1
    python netgate_monitor.py toggle 192.168.1.20 2
    python netgate_monitor.py alloff 192.168.1.20
"""

import argparse
import json
import socket
import sys

try:
    import requests
except ImportError:
    requests = None

ANNOUNCE_PORT = 50020
COMMAND_PORT = 50021
VALID_ACTIONS = ("on", "off", "toggle")


def _udp_listen(timeout: float):
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    sock.bind(("", ANNOUNCE_PORT))
    sock.settimeout(timeout)
    devices = {}
    try:
        while True:
            data, addr = sock.recvfrom(1024)
            try:
                payload = json.loads(data.decode("utf-8"))
            except (ValueError, UnicodeDecodeError):
                continue
            devices[addr[0]] = payload
    except socket.timeout:
        pass
    finally:
        sock.close()
    return devices


def _channel_summary(payload: dict) -> str:
    parts = []
    for ch in payload.get("channels", []):
        state = "ON" if ch.get("on") else "off"
        remaining = ch.get("remaining_ms", 0)
        if remaining:
            state += f"({(remaining + 999) // 1000}s)"
        parts.append(f"{ch.get('id')}:{state}")
    return " ".join(parts)


def cmd_discover(args):
    devices = _udp_listen(args.timeout)
    if not devices:
        print("No NetGate gates found on the LAN.")
        return
    for ip, payload in sorted(devices.items()):
        print(f"{ip:16s} {payload.get('device', '?'):12s} "
              f"rssi={payload.get('rssi', 0):4d} "
              f"uptime={payload.get('uptime_ms', 0)}ms")
        print(f"{'':16s} {_channel_summary(payload)}")


def cmd_listen(args):
    print(f"Listening on UDP {ANNOUNCE_PORT} (Ctrl-C to stop)...")
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    sock.bind(("", ANNOUNCE_PORT))
    try:
        while True:
            data, addr = sock.recvfrom(1024)
            print(f"[{addr[0]}] {data.decode('utf-8', errors='replace')}")
    except KeyboardInterrupt:
        pass
    finally:
        sock.close()


def _require_requests():
    if requests is None:
        sys.exit("Missing dependency: run `pip install -r requirements.txt`")


def cmd_status(args):
    _require_requests()
    resp = requests.get(f"http://{args.ip}/status", timeout=5)
    resp.raise_for_status()
    print(json.dumps(resp.json(), indent=2, ensure_ascii=False))


def _post_channel(ip: str, action: str, channel: int, seconds: int):
    params = {"n": channel, "action": action}
    if seconds is not None:
        params["seconds"] = seconds
    resp = requests.post(f"http://{ip}/channel", params=params, timeout=5)
    resp.raise_for_status()
    print(json.dumps(resp.json(), indent=2, ensure_ascii=False))


def cmd_on(args):
    _require_requests()
    _post_channel(args.ip, "on", args.channel, args.seconds)


def cmd_off(args):
    _require_requests()
    _post_channel(args.ip, "off", args.channel, None)


def cmd_toggle(args):
    _require_requests()
    _post_channel(args.ip, "toggle", args.channel, None)


def cmd_alloff(args):
    _require_requests()
    resp = requests.post(f"http://{args.ip}/alloff", timeout=5)
    resp.raise_for_status()
    print(json.dumps(resp.json(), indent=2, ensure_ascii=False))


def main():
    parser = argparse.ArgumentParser(description="NetGate LAN monitor")
    sub = parser.add_subparsers(dest="command", required=True)

    p_disc = sub.add_parser("discover", help="list gates seen on the LAN")
    p_disc.add_argument("--timeout", type=float, default=3.0)
    p_disc.set_defaults(func=cmd_discover)

    p_listen = sub.add_parser("listen", help="stream UDP status announcements")
    p_listen.set_defaults(func=cmd_listen)

    p_status = sub.add_parser("status", help="read gate JSON status")
    p_status.add_argument("ip")
    p_status.set_defaults(func=cmd_status)

    p_on = sub.add_parser("on", help="switch a channel on (optional timed off)")
    p_on.add_argument("ip")
    p_on.add_argument("channel", type=int)
    p_on.add_argument("--seconds", type=int, default=None,
                      help="auto-off countdown in seconds")
    p_on.set_defaults(func=cmd_on)

    p_off = sub.add_parser("off", help="switch a channel off")
    p_off.add_argument("ip")
    p_off.add_argument("channel", type=int)
    p_off.set_defaults(func=cmd_off)

    p_toggle = sub.add_parser("toggle", help="toggle a channel")
    p_toggle.add_argument("ip")
    p_toggle.add_argument("channel", type=int)
    p_toggle.set_defaults(func=cmd_toggle)

    p_all = sub.add_parser("alloff", help="switch every channel off")
    p_all.add_argument("ip")
    p_all.set_defaults(func=cmd_alloff)

    args = parser.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
