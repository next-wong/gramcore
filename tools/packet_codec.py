"""Host-side frame codec for the GramCore scale serial link."""

import struct

SOF0 = 0xA5
SOF1 = 0x5A
MAX_PAYLOAD = 32
FRAME_OVERHEAD = 6

MSG_CMD_TARE = 0x01
MSG_CMD_STREAM = 0x02
MSG_CMD_PROFILE = 0x03
MSG_CMD_GET_SETTINGS = 0x05
MSG_CMD_SET_SCALE = 0x06
MSG_RESPONSE = 0x80
MSG_TELEMETRY = 0x81

STATUS_NAMES = {
    0: "OK",
    1: "BAD_ARG",
    2: "STORAGE_ERROR",
    3: "NOT_READY",
}


def crc8(data):
    crc = 0
    for value in data:
        crc ^= value
        for _ in range(8):
            if crc & 0x80:
                crc = ((crc << 1) ^ 0x07) & 0xFF
            else:
                crc = (crc << 1) & 0xFF
    return crc


def encode_frame(msg_type, seq, payload=b""):
    payload = bytes(payload)
    if len(payload) > MAX_PAYLOAD:
        raise ValueError("payload too long")
    body = bytes([msg_type, seq, len(payload)]) + payload
    return bytes([SOF0, SOF1]) + body + bytes([crc8(body)])


def cmd_tare(seq):
    return encode_frame(MSG_CMD_TARE, seq)


def cmd_stream(seq, enabled):
    return encode_frame(MSG_CMD_STREAM, seq, bytes([1 if enabled else 0]))


def cmd_profile(seq, profile):
    if profile not in (0, 1, 2):
        raise ValueError("profile must be 0, 1 or 2")
    return encode_frame(MSG_CMD_PROFILE, seq, bytes([profile]))


def cmd_get_settings(seq):
    return encode_frame(MSG_CMD_GET_SETTINGS, seq)


def cmd_set_scale(seq, mg_per_count_q16):
    return encode_frame(MSG_CMD_SET_SCALE, seq, struct.pack("<I", mg_per_count_q16 & 0xFFFFFFFF))


class FrameParser:
    """Incremental byte parser matching firmware/protocol.c."""

    def __init__(self):
        self.stage = 0
        self.msg_type = 0
        self.seq = 0
        self.length = 0
        self.payload = bytearray()
        self.crc = 0

    def feed(self, data):
        frames = []
        for byte in bytes(data):
            frame = self._feed_byte(byte)
            if frame is not None:
                frames.append(frame)
        return frames

    def _feed_byte(self, byte):
        if self.stage == 0:
            if byte == SOF0:
                self.stage = 1
        elif self.stage == 1:
            if byte == SOF1:
                self.stage = 2
            elif byte != SOF0:
                self.stage = 0
        elif self.stage == 2:
            self.msg_type = byte
            self.crc = _crc8_update(0, byte)
            self.stage = 3
        elif self.stage == 3:
            self.seq = byte
            self.crc = _crc8_update(self.crc, byte)
            self.stage = 4
        elif self.stage == 4:
            if byte > MAX_PAYLOAD:
                self.stage = 0
                return None
            self.length = byte
            self.payload = bytearray()
            self.crc = _crc8_update(self.crc, byte)
            self.stage = 6 if byte == 0 else 5
        elif self.stage == 5:
            self.payload.append(byte)
            self.crc = _crc8_update(self.crc, byte)
            if len(self.payload) >= self.length:
                self.stage = 6
        elif self.stage == 6:
            self.stage = 0
            if byte == self.crc:
                return {
                    "type": self.msg_type,
                    "seq": self.seq,
                    "payload": bytes(self.payload),
                }
        return None


def _crc8_update(crc, byte):
    crc ^= byte
    for _ in range(8):
        if crc & 0x80:
            crc = ((crc << 1) ^ 0x07) & 0xFF
        else:
            crc = (crc << 1) & 0xFF
    return crc


def decode_telemetry(payload):
    if len(payload) < 32:
        raise ValueError("telemetry payload too short")
    flags = payload[0]
    profile = payload[1]
    mass_mg, raw, filtered, creep, gross, zero = struct.unpack_from("<iiiiii", payload, 2)
    rate, count = struct.unpack_from("<HI", payload, 26)
    return {
        "flags": flags,
        "profile": profile,
        "mass_mg": mass_mg,
        "mass_g": mass_mg / 1000.0,
        "raw": raw,
        "filtered": filtered,
        "creep": creep,
        "gross": gross,
        "zero": zero,
        "rate_hz": rate,
        "sample_count": count,
        "stable": bool(flags & 0x01),
        "auto_zero": bool(flags & 0x02),
        "user_tare": bool(flags & 0x04),
        "hold": bool(flags & 0x08),
        "sensor_bad": bool(flags & 0x10),
        "primed": bool(flags & 0x20),
    }


def decode_settings(data):
    if len(data) < 22:
        raise ValueError("settings payload too short")
    values = struct.unpack_from("<IIIII", data, 0)
    return {
        "mg_per_count_q16": values[0],
        "creep_k1_q16": values[1],
        "creep_k2_q16": values[2],
        "creep_alpha1_q16": values[3],
        "creep_alpha2_q16": values[4],
        "filter_profile": data[20],
        "stream_enabled": data[21],
    }
