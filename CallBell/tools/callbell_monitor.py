#!/usr/bin/env python3
"""CallBell LAN monitor.

Discovers CallBell terminals through UDP broadcasts, reads their queue and
status over HTTP, and rings or acknowledges calls remotely.

Usage examples:
    python callbell_monitor.py discover
    python callbell_monitor.py listen
    python callbell_monitor.py status 192.168.1.20
    python callbell_monitor.py queue 192.168.1.20
    python callbell_monitor.py ring 192.168.1.20 --source desk --text "help"
    python callbell_monitor.py ack 192.168.1.20 [--seq 1]
"""

import argparse
import json
import socket
import sys

try:
    import requests
except ImportError:
    requests = None

ANNOUNCE_PORT = 50010
COMMAND_PORT = 50011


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
        print("No CallBell terminals found on the LAN.")
        return
    for ip, payload in sorted(devices.items()):
        print(f"{ip:16s} {payload.get('device', '?'):14s} "
              f"pending={payload.get('pending', 0)} "
              f"source={payload.get('source', '')!r} "
              f"text={payload.get('text', '')!r}")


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


def cmd_queue(args):
    _require_requests()
    resp = requests.get(f"http://{args.ip}/queue", timeout=5)
    resp.raise_for_status()
    print(json.dumps(resp.json(), indent=2, ensure_ascii=False))


def cmd_ring(args):
    _require_requests()
    resp = requests.post(
        f"http://{args.ip}/bell",
        params={"source": args.source, "text": args.text},
        timeout=5,
    )
    resp.raise_for_status()
    print(json.dumps(resp.json(), indent=2, ensure_ascii=False))


def cmd_ack(args):
    _require_requests()
    params = {"seq": args.seq} if args.seq else None
    resp = requests.post(f"http://{args.ip}/ack", params=params, timeout=5)
    resp.raise_for_status()
    print(json.dumps(resp.json(), indent=2, ensure_ascii=False))


def main():
    parser = argparse.ArgumentParser(description="CallBell LAN monitor")
    sub = parser.add_subparsers(dest="command", required=True)

    p_disc = sub.add_parser("discover", help="list terminals seen on the LAN")
    p_disc.add_argument("--timeout", type=float, default=3.0)
    p_disc.set_defaults(func=cmd_discover)

    p_listen = sub.add_parser("listen", help="stream UDP status announcements")
    p_listen.set_defaults(func=cmd_listen)

    p_status = sub.add_parser("status", help="read terminal JSON status")
    p_status.add_argument("ip")
    p_status.set_defaults(func=cmd_status)

    p_queue = sub.add_parser("queue", help="read the pending call queue")
    p_queue.add_argument("ip")
    p_queue.set_defaults(func=cmd_queue)

    p_ring = sub.add_parser("ring", help="enqueue a remote call message")
    p_ring.add_argument("ip")
    p_ring.add_argument("--source", default="remote")
    p_ring.add_argument("--text", default="call")
    p_ring.set_defaults(func=cmd_ring)

    p_ack = sub.add_parser("ack", help="acknowledge a call (head item or by seq)")
    p_ack.add_argument("ip")
    p_ack.add_argument("--seq", type=int, default=0)
    p_ack.set_defaults(func=cmd_ack)

    args = parser.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
