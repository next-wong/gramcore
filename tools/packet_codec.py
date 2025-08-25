"""Host-side frame codec for the GramCore scale serial link."""

import struct

SOF0 = 0xA5
SOF1 = 0x5A
MAX_PAYLOAD = 32
FRAME_OVERHEAD = 6

