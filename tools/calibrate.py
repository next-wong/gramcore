#!/usr/bin/env python3
"""Compute mg-per-count calibration and optionally send it to the scale."""

import argparse
import sys
import time

import packet_codec as codec


def compute_scale_q16(raw1, mass1_g, raw2, mass2_g):
    delta_raw = raw2 - raw1
    delta_mg = (mass2_g - mass1_g) * 1000.0
    if delta_raw == 0:
        raise ValueError("The two calibration points have the same raw ADC value; cannot compute")
    q16 = int(round(delta_mg * 65536.0 / delta_raw))
    if q16 < 1000 or q16 > 2000000:
        raise ValueError(
            "Computed result {} is outside the reasonable range [1000, 2000000]; check the calibration points, polarity, or wiring".format(q16)
        )
    return q16


def send_calibration(port_name, baud, q16, timeout=1.5):
    try:
        import serial  # type: ignore
    except ImportError as exc:
        raise SystemExit("pyserial is required to send to the device: python -m pip install pyserial") from exc

    port = serial.Serial(port_name, baud, timeout=0.05)
    parser = codec.FrameParser()
    try:
        port.write(codec.cmd_set_scale(1, q16))
        deadline = time.time() + timeout
        while time.time() < deadline:
            data = port.read(128)
            if not data:
                continue
            for frame in parser.feed(data):
                if frame["type"] == codec.MSG_RESPONSE and len(frame["payload"]) >= 2:
                    command = frame["payload"][0]
                    status = frame["payload"][1]
                    if command == codec.MSG_CMD_SET_SCALE:
                        return status
        return None
    finally:
        port.close()


def main():
    parser = argparse.ArgumentParser(description="Two-point calibration for the GramCore scale")
    parser.add_argument("--raw1", type=int, required=True, help="Raw ADC value at no load or at the first calibration point")
    parser.add_argument("--mass1", type=float, required=True, help="Mass at the first calibration point (grams)")
    parser.add_argument("--raw2", type=int, required=True, help="Raw ADC value at the second calibration point")
    parser.add_argument("--mass2", type=float, required=True, help="Mass at the second calibration point (grams)")
    parser.add_argument("--port", help="Optional: serial device to write the computed value directly to the device")
    parser.add_argument("--baud", type=int, default=115200)
    args = parser.parse_args()

    try:
        q16 = compute_scale_q16(args.raw1, args.mass1, args.raw2, args.mass2)
    except ValueError as exc:
        print("Calibration failed: {}".format(exc), file=sys.stderr)
        return 1

    print("ADC delta : {} counts".format(args.raw2 - args.raw1))
    print("Mass delta : {:.3f} g".format(args.mass2 - args.mass1))
    print("Q16 ratio : {}".format(q16))
    print("Default config : #define GC_DEFAULT_MG_PER_COUNT_Q16 {}u".format(q16))
    print("Command payload : {}".format(codec.cmd_set_scale(1, q16).hex(" ")))

    if args.port:
        status = send_calibration(args.port, args.baud, q16)
        if status is None:
            print("Device did not respond", file=sys.stderr)
            return 2
        label = codec.STATUS_NAMES.get(status, str(status))
        print("Write result : {} ({})".format(label, status))
        if status != 0:
            return 3
    return 0


if __name__ == "__main__":
    sys.exit(main())
