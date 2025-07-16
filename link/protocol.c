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

