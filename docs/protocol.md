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

