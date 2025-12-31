#!/usr/bin/env python3
"""Read GramCore telemetry frames from a serial port or binary capture."""

import argparse
import collections
import csv
import sys
import time

import packet_codec as codec


def make_serial_port(port, baud):
    try:
        import serial  # type: ignore
    except ImportError as exc:
        raise SystemExit("pyserial is required to access the serial port: python -m pip install pyserial") from exc
    return serial.Serial(port, baud, timeout=0.05)


def format_flags(info):
    names = []
    if info["stable"]:
        names.append("STABLE")
    else:
        names.append("MOVE")
    if not info["primed"]:
        names.append("INIT")
    if info["user_tare"]:
        names.append("TARE")
    if info["auto_zero"]:
        names.append("AUTO0")
    if info["hold"]:
        names.append("HOLD")
    if info["sensor_bad"]:
        names.append("NOADC")
    return " ".join(names)


def write_csv_row(writer, info, host_time):
    writer.writerow([
        f"{host_time:.3f}",
        info["mass_mg"],
        f"{info['mass_g']:.3f}",
        info["raw"],
        info["filtered"],
        info["creep"],
        info["gross"],
        info["zero"],
        info["rate_hz"],
        info["sample_count"],
        int(info["stable"]),
        int(info["auto_zero"]),
        int(info["user_tare"]),
        int(info["hold"]),
        int(info["sensor_bad"]),
        info["profile"],
    ])


def draw_ascii(values, mass_g):
    if not values:
        return
    low = min(values)
    high = max(values)
    span = max(high - low, 1.0)
    width = 40
    position = int((mass_g - low) / span * (width - 1))
    position = max(0, min(width - 1, position))
    line = ["-"] * width
    line[position] = "*"
    print("    [{:.2f} .. {:.2f}] |{}|".format(low, high, "".join(line)))


def handle_frame(frame, args, writer, history):
    msg_type = frame["type"]
    payload = frame["payload"]

    if msg_type == codec.MSG_TELEMETRY:
        info = codec.decode_telemetry(payload)
        observed = time.time()
        if not args.quiet:
            print("[{:8.2f}s] {:>9.3f} g | raw={} flt={} creep={} rate={}Hz | {}".format(
                observed - args.start_time,
                info["mass_g"],
                info["raw"],
                info["filtered"],
                info["creep"],
                info["rate_hz"],
                format_flags(info),
            ))
        if writer is not None:
            write_csv_row(writer, info, observed)
        if args.ascii:
            history.append(info["mass_g"])
            draw_ascii(history, info["mass_g"])
    elif msg_type == codec.MSG_RESPONSE:
        if len(payload) >= 2:
            command = payload[0]
            status = payload[1]
            label = codec.STATUS_NAMES.get(status, str(status))
            if command == codec.MSG_CMD_GET_SETTINGS and status == 0:
                try:
                    settings = codec.decode_settings(payload[2:])
                    print("Response: get settings OK -> {}".format(settings))
                    return
                except ValueError:
                    pass
            print("Response: cmd=0x{:02X} status={} ({})".format(command, status, label))
    elif not args.quiet:
        print("Frame: type=0x{:02X} seq={} len={}".format(
            msg_type, frame["seq"], len(payload)))


def process_bytes(parser, data, args, writer, history):
    for frame in parser.feed(data):
        handle_frame(frame, args, writer, history)


def run_file(args, csv_writer):
    parser = codec.FrameParser()
    history = collections.deque(maxlen=40)
    with open(args.file, "rb") as handle:
        while True:
            chunk = handle.read(256)
            if not chunk:
                break
            process_bytes(parser, chunk, args, csv_writer, history)


def run_serial(args, csv_writer):
    port = make_serial_port(args.port, args.baud)
    parser = codec.FrameParser()
    history = collections.deque(maxlen=40)
    try:
        if not args.no_start:
            port.write(codec.cmd_stream(1, True))
        if args.tare:
            port.write(codec.cmd_tare(2))
        deadline = args.start_time + args.duration if args.duration > 0 else None
        while deadline is None or time.time() < deadline:
            data = port.read(256)
            if data:
                process_bytes(parser, data, args, csv_writer, history)
    except KeyboardInterrupt:
        print("\nStopped receiving")
    finally:
        port.close()


def main():
    parser = argparse.ArgumentParser(description="GramCore scale serial monitor")
    parser.add_argument("--port", help="Serial device, e.g. COM3 or /dev/ttyUSB0")
    parser.add_argument("--baud", type=int, default=115200, help="Baud rate, default 115200")
    parser.add_argument("--file", help="Read from a binary capture file instead of a serial port")
    parser.add_argument("--csv", help="Also write a CSV file")
    parser.add_argument("--duration", type=float, default=0.0, help="Seconds to receive from the serial port, 0 means run forever")
    parser.add_argument("--ascii", action="store_true", help="Print a simple text waveform")
    parser.add_argument("--tare", action="store_true", help="Send a tare command after connecting")
    parser.add_argument("--no-start", action="store_true", help="Do not start the data stream automatically after connecting")
    parser.add_argument("--quiet", action="store_true", help="Only output responses and summary")
    args = parser.parse_args()

    if not args.port and not args.file:
        parser.error("--port or --file is required")

    args.start_time = time.time()
    csv_file = None
    csv_writer = None
    if args.csv:
        csv_file = open(args.csv, "w", newline="", encoding="utf-8")
        csv_writer = csv.writer(csv_file)
        csv_writer.writerow([
            "host_time", "mass_mg", "mass_g", "raw", "filtered", "creep",
            "gross", "zero", "rate_hz", "sample_count", "stable", "auto_zero",
            "user_tare", "hold", "sensor_bad", "profile",
        ])

    try:
        if args.file:
            run_file(args, csv_writer)
        else:
            run_serial(args, csv_writer)
    finally:
        if csv_file is not None:
            csv_file.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
