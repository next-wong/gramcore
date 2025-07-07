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
