#!/usr/bin/env python3
"""TinyRacer UDP teleop console.

Sends motion commands to the robot over UDP and prints the telemetry reply.
Standard library only.

Usage:
    python racer_teleop.py 192.168.1.40
    python racer_teleop.py 192.168.1.40 --port 50002

Keys: f forward, b backward, l left, r right, s stop, a auto, m manual, q quit
"""

import argparse
import json
import socket
import sys

KEY_MAP = {
    "f": "forward",
    "b": "backward",
    "l": "left",
    "r": "right",
    "s": "stop",
    "a": "auto",
    "m": "manual",
}


def main():
    parser = argparse.ArgumentParser(description="TinyRacer UDP teleop")
    parser.add_argument("ip", help="robot IP address")
    parser.add_argument("--port", type=int, default=50002)
    args = parser.parse_args()

    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.settimeout(1.0)

    print(f"Connected to {args.ip}:{args.port}. Keys: f b l r s a m, q to quit.")
    while True:
        try:
            key = input("> ").strip().lower()
        except (EOFError, KeyboardInterrupt):
            break
        if key == "q":
            break
        if key not in KEY_MAP:
            print("Unknown key.")
            continue

        command = KEY_MAP[key]
        sock.sendto((command + "\n").encode("utf-8"), (args.ip, args.port))
        try:
            data, _ = sock.recvfrom(1024)
            reply = json.loads(data.decode("utf-8"))
            print(f"mode={reply.get('mode')} motion={reply.get('motion')} "
                  f"distance={reply.get('distance_cm')}cm")
        except socket.timeout:
            print(f"sent: {command} (no reply)")
        except (ValueError, UnicodeDecodeError):
            print(f"sent: {command}")

    sock.sendto(b"stop\n", (args.ip, args.port))
    sock.close()
    sys.exit(0)


if __name__ == "__main__":
    main()
