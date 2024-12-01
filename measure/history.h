#ifndef GC_HISTORY_H
#define GC_HISTORY_H

#include <stdint.h>

#include "build_config.h"

typedef struct {
  int32_t samples[GC_HISTORY_DEPTH];
  uint16_t head;
  uint16_t count;
} GcHistory;

