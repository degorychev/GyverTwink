#!/usr/bin/env python3
"""Preview the measured tree map locally, or save it via the geometry API."""
import argparse
from fractions import Fraction
from math import floor
from urllib.parse import urlencode
from urllib.request import build_opener, ProxyHandler, Request

ANCHORS = (25, 68, 110, 150, 185, 211, 234, 246, 262, 282, 297)


def wire(i):
    return i + i // 50


def make_map():
    a = list(map(wire, ANCHORS[:8]))
    bottom = Fraction(a[0], a[1] - a[0])
    top = bottom + 7 + Fraction(wire(249) - a[7], a[7] - a[6])
    height = top * 20 + 30
    points = []
    j = 0
    for i in range(250):
        if j < 6 and wire(i) >= a[j + 1]:
            j += 1
        t = Fraction(wire(i) - a[j], a[j + 1] - a[j])
        x = round(256 * t) % 256
        y = floor((bottom + j + t) * 20 * 255 / height + 0.5)
        points.append((x, y))
    for k, size in enumerate((24, 16, 16)):
        y = floor((height - (2 - k) * 10) * 255 / height + 0.5)
        for _ in range(size):
            x = round(-256 * (len(points) - ANCHORS[8 + k]) / size) % 256
            points.append((x, y))
    return points


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--ip", default="192.168.1.148")
    action = parser.add_mutually_exclusive_group()
    action.add_argument("--send", action="store_true", help="replace calibration with measured anchors")
    action.add_argument("--check", action="store_true", help="compare without writing")
    args = parser.parse_args()
    points = make_map()
    print(len(points), "LEDs, front:", [i for i, (x, _) in enumerate(points) if not x])
    if not (args.check or args.send):
        return
    op = build_opener(ProxyHandler({}))

    def request(path, data=None):
        req = Request(f"http://{args.ip}/{path}", data, {"Content-Type": "text/plain"})
        with op.open(req, timeout=8) as response:
            return response.read()

    url = "geometry?" + urlencode(list(enumerate(ANCHORS)))
    expected = b"".join(map(bytes, points))
    if request(url) != expected:
        raise SystemExit("Preview differs from reference, no changes made")
    if args.send and request(url, b"save") != expected:
        raise SystemExit("Unexpected save response")
    frame = request("frame")
    if len(frame) != 1530 or list(zip(frame[::5], frame[1::5])) != points:
        raise SystemExit("Device map differs from reference")
    print("Verified all 306 coordinates")


if __name__ == "__main__":
    main()
