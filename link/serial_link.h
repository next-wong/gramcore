#ifndef GC_SERIAL_LINK_H
#define GC_SERIAL_LINK_H

#include <stdbool.h>
#include <stdint.h>

#include "settings.h"
#include "weight_engine.h"

// Host command callbacks, implemented by the application layer
typedef struct {
  void (*cmd_tare)(void);
  void (*cmd_stream)(uint8_t enabled);
  void (*cmd_profile)(uint8_t profile);
