#!/usr/bin/env python3
"""LinkTally LAN monitor.

Discovers LinkTally terminals through UDP broadcasts, reads their status over
HTTP, and sends remote state commands.

Usage examples:
    python linktally_monitor.py discover
    python linktally_monitor.py listen
    python linktally_monitor.py status 192.168.1.20
    python linktally_monitor.py set 192.168.1.20 busy
"""

import argparse
import json
import socket
import sys

try:
    import requests
except ImportError:
    requests = None

ANNOUNCE_PORT = 50000
COMMAND_PORT = 50001
VALID_STATES = ("available", "busy", "away", "offline")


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


def cmd_discover(args):
    devices = _udp_listen(args.timeout)
    if not devices:
        print("No LinkTally terminals found on the LAN.")
        return
    for ip, payload in sorted(devices.items()):
        print(f"{ip:16s} {payload.get('state', '?'):10s} "
              f"{payload.get('label', '?'):10s} presses={payload.get('presses', 0)}")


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


def cmd_set(args):
    _require_requests()
    resp = requests.post(f"http://{args.ip}/state",
                         params={"state": args.state}, timeout=5)
    resp.raise_for_status()
    print(json.dumps(resp.json(), indent=2, ensure_ascii=False))


def main():
    parser = argparse.ArgumentParser(description="LinkTally LAN monitor")
    sub = parser.add_subparsers(dest="command", required=True)

    p_disc = sub.add_parser("discover", help="list terminals seen on the LAN")
    p_disc.add_argument("--timeout", type=float, default=3.0)
    p_disc.set_defaults(func=cmd_discover)

    p_listen = sub.add_parser("listen", help="stream UDP status announcements")
    p_listen.set_defaults(func=cmd_listen)

    p_status = sub.add_parser("status", help="read terminal JSON status")
    p_status.add_argument("ip")
    p_status.set_defaults(func=cmd_status)

    p_set = sub.add_parser("set", help="remote-set terminal state")
    p_set.add_argument("ip")
    p_set.add_argument("state", choices=VALID_STATES)
    p_set.set_defaults(func=cmd_set)

    args = parser.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
