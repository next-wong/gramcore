# Serial Protocol

The physical layer is USART2: PA2 transmits, PA3 receives, default 115200 baud, 8N1. The protocol uses little-endian binary frames, and both host and device can initiate transmission.

## Frame Format

| Offset | Length | Field | Description |
| --- | --- | --- | --- |
| 0 | 1 | SOF0 | Fixed `0xA5` |
| 1 | 1 | SOF1 | Fixed `0x5A` |
| 2 | 1 | type | Message type |
| 3 | 1 | seq | Sender's incrementing sequence number |
| 4 | 1 | length | Payload length, maximum 32 |
| 5 | length | payload | Payload data |
| 5+length | 1 | crc8 | Computed over type, seq, length, payload |

CRC8 uses polynomial `0x07` and initial value `0x00`, computed bit by bit with MSB first:

```text
crc ^= byte
Repeat 8 times:
  if the MSB of crc is 1: crc = (crc << 1) ^ 0x07
  else: crc = crc << 1
```

## Message Types

| Type | Name | Direction | Payload |
| --- | --- | --- | --- |
| `0x01` | Zero/tare | Host -> Device | None |
| `0x02` | Data stream switch | Host -> Device | 1 byte: 0 off, non-zero on |
| `0x03` | Filter preset | Host -> Device | 1 byte: 0 FAST, 1 NORM, 2 SLOW |
| `0x05` | Query settings | Host -> Device | None |
| `0x06` | Set calibration coefficient | Host -> Device | 4-byte Q16 unsigned integer |
| `0x80` | Command response | Device -> Host | Byte 0 is the original command type, byte 1 is the status, followed by data |
| `0x81` | Telemetry data | Device -> Host | Fixed 32 bytes |

Status codes: `0` success, `1` parameter error, `2` storage failure, `3` not ready yet.

## Telemetry Payload (0x81, 32 bytes)

| Offset | Type | Field |
| --- | --- | --- |
| 0 | u8 | Flags: bit0 stable, bit1 auto-zero, bit2 user tare, bit3 display hold, bit4 sensor fault, bit5 warm-up complete |
| 1 | u8 | Current filter preset |
| 2 | i32 | Weight, in milligrams |
| 6 | i32 | Raw ADC value |
| 10 | i32 | Filtered raw counts |
| 14 | i32 | Creep compensation amount |
| 18 | i32 | Gross raw counts after zero subtraction |
| 22 | i32 | Current zero offset |
| 26 | u16 | Estimated sample rate (Hz) |
| 28 | u32 | Number of samples processed |

All multi-byte integers are little-endian.

## Settings Query Response (response data for 0x05)

The first two bytes of the response payload are `0x05` and the status code, followed by 22 bytes of settings content:

| Offset | Type | Field |
| --- | --- | --- |
| 0 | u32 | `mg_per_count_q16` |
| 4 | u32 | Creep coefficient k1 (Q16) |
| 8 | u32 | Creep coefficient k2 (Q16) |
| 12 | u32 | Creep tracking coefficient alpha1 (Q16) |
| 16 | u32 | Creep tracking coefficient alpha2 (Q16) |
| 20 | u8 | Filter preset |
| 21 | u8 | Data stream switch |

## Examples

Enable data stream (sequence 1):

```text
A5 5A 02 01 01 01 <crc8>
```

Query settings (sequence 1):

```text
A5 5A 05 01 00 <crc8>
```

Set calibration coefficient to 38826 (Q16, sequence 1):

```text
A5 5A 06 01 04 AA 97 00 00 <crc8>
```

The host-side tool `tools/packet_codec.py` provides frame encoding, parsing, and telemetry field decoding; both `tools/scale_monitor.py` and `tools/calibrate.py` are built on this module.
