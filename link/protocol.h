#ifndef GC_PROTOCOL_H
#define GC_PROTOCOL_H

#include <stdbool.h>
#include <stdint.h>

#include "build_config.h"

#define GC_FRAME_SOF0 0xA5u
#define GC_FRAME_SOF1 0x5Au
#define GC_FRAME_OVERHEAD 6u

typedef enum {
  GC_MSG_CMD_TARE = 0x01,
  GC_MSG_CMD_STREAM = 0x02,
  GC_MSG_CMD_PROFILE = 0x03,
  GC_MSG_CMD_GET_SETTINGS = 0x05,
  GC_MSG_CMD_SET_SCALE = 0x06,
  GC_MSG_RESPONSE = 0x80,
  GC_MSG_TELEMETRY = 0x81
} GcMessageType;

typedef enum {
  GC_STATUS_OK = 0,
  GC_STATUS_BAD_ARG = 1,
  GC_STATUS_STORAGE_ERROR = 2,
  GC_STATUS_NOT_READY = 3
} GcStatus;

typedef struct {
  uint8_t type;
  uint8_t seq;
  uint8_t length;
  uint8_t payload[GC_LINK_FRAME_MAX_PAYLOAD];
} GcFrame;

typedef struct {
  uint8_t stage;
  uint8_t type;
  uint8_t seq;
  uint8_t length;
  uint8_t index;
  uint8_t crc;
  uint8_t payload[GC_LINK_FRAME_MAX_PAYLOAD];
} GcFrameParser;

void protocol_parser_init(GcFrameParser* parser);

// Parse byte by byte; returns true when a complete, CRC-valid frame is received
bool protocol_parse_byte(GcFrameParser* parser, uint8_t byte,
                         GcFrame* out_frame);

// Returns the total encoded length, or 0 if capacity is insufficient
uint32_t protocol_encode(uint8_t* out, uint32_t capacity, uint8_t type,
                         uint8_t seq, const uint8_t* payload, uint8_t length);

uint8_t protocol_crc8(const uint8_t* data, uint32_t length);

void protocol_put_u16(uint8_t* dst, uint16_t value);
uint16_t protocol_get_u16(const uint8_t* src);
void protocol_put_u32(uint8_t* dst, uint32_t value);
uint32_t protocol_get_u32(const uint8_t* src);
void protocol_put_i32(uint8_t* dst, int32_t value);
int32_t protocol_get_i32(const uint8_t* src);

#endif
