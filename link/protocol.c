#include "protocol.h"

#include <stddef.h>
#include <string.h>

static uint8_t crc8_update(uint8_t crc, uint8_t byte) {
  crc ^= byte;
  for (int i = 0; i < 8; ++i) {
    if ((crc & 0x80u) != 0u) {
      crc = (uint8_t)((crc << 1) ^ 0x07u);
    } else {
      crc = (uint8_t)(crc << 1);
    }
  }
  return crc;
}

uint8_t protocol_crc8(const uint8_t* data, uint32_t length) {
  uint8_t crc = 0;
  for (uint32_t i = 0; i < length; ++i) {
    crc = crc8_update(crc, data[i]);
  }
  return crc;
}

void protocol_parser_init(GcFrameParser* parser) {
  if (parser != NULL) {
    memset(parser, 0, sizeof(*parser));
  }
}

bool protocol_parse_byte(GcFrameParser* parser, uint8_t byte,
                         GcFrame* out_frame) {
  if (parser == NULL) {
    return false;
  }

  switch (parser->stage) {
    case 0:
      if (byte == GC_FRAME_SOF0) {
        parser->stage = 1;
      }
      break;
    case 1:
      if (byte == GC_FRAME_SOF1) {
        parser->stage = 2;
      } else if (byte != GC_FRAME_SOF0) {
        parser->stage = 0;
      }
      break;
    case 2:
      parser->type = byte;
      parser->crc = crc8_update(0, byte);
      parser->stage = 3;
      break;
    case 3:
      parser->seq = byte;
      parser->crc = crc8_update(parser->crc, byte);
      parser->stage = 4;
      break;
    case 4:
      if (byte > GC_LINK_FRAME_MAX_PAYLOAD) {
        parser->stage = 0;
        break;
      }
      parser->length = byte;
      parser->index = 0;
      parser->crc = crc8_update(parser->crc, byte);
      parser->stage = (byte == 0u) ? 6u : 5u;
      break;
    case 5:
      parser->payload[parser->index++] = byte;
      parser->crc = crc8_update(parser->crc, byte);
      if (parser->index >= parser->length) {
        parser->stage = 6;
      }
      break;
    case 6:
      parser->stage = 0;
      if (byte != parser->crc) {
        break;
      }
      if (out_frame != NULL) {
        out_frame->type = parser->type;
        out_frame->seq = parser->seq;
        out_frame->length = parser->length;
        if (parser->length > 0u) {
          memcpy(out_frame->payload, parser->payload, parser->length);
        }
      }
      return true;
    default:
      parser->stage = 0;
      break;
  }
  return false;
}

uint32_t protocol_encode(uint8_t* out, uint32_t capacity, uint8_t type,
                         uint8_t seq, const uint8_t* payload, uint8_t length) {
  if (out == NULL || length > GC_LINK_FRAME_MAX_PAYLOAD) {
    return 0;
  }
  const uint32_t total = GC_FRAME_OVERHEAD + (uint32_t)length;
  if (capacity < total) {
    return 0;
  }

  out[0] = GC_FRAME_SOF0;
  out[1] = GC_FRAME_SOF1;
  out[2] = type;
  out[3] = seq;
  out[4] = length;
  if (length > 0u && payload != NULL) {
    memcpy(&out[5], payload, length);
  }
  out[5u + length] = protocol_crc8(&out[2], 3u + (uint32_t)length);
  return total;
}

void protocol_put_u16(uint8_t* dst, uint16_t value) {
  dst[0] = (uint8_t)(value & 0xFFu);
  dst[1] = (uint8_t)((value >> 8) & 0xFFu);
}

uint16_t protocol_get_u16(const uint8_t* src) {
  return (uint16_t)((uint16_t)src[0] | ((uint16_t)src[1] << 8));
}

void protocol_put_u32(uint8_t* dst, uint32_t value) {
  dst[0] = (uint8_t)(value & 0xFFu);
  dst[1] = (uint8_t)((value >> 8) & 0xFFu);
  dst[2] = (uint8_t)((value >> 16) & 0xFFu);
  dst[3] = (uint8_t)((value >> 24) & 0xFFu);
}

uint32_t protocol_get_u32(const uint8_t* src) {
  return (uint32_t)src[0] | ((uint32_t)src[1] << 8) |
         ((uint32_t)src[2] << 16) | ((uint32_t)src[3] << 24);
}

void protocol_put_i32(uint8_t* dst, int32_t value) {
  protocol_put_u32(dst, (uint32_t)value);
}

int32_t protocol_get_i32(const uint8_t* src) {
  return (int32_t)protocol_get_u32(src);
}
