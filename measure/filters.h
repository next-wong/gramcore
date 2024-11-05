#ifndef GC_FILTERS_H
#define GC_FILTERS_H

#include <stdbool.h>
#include <stdint.h>

// Median filter + adaptive exponential smoothing
typedef struct {
  int32_t median_window[3];
  uint8_t median_count;
  uint8_t median_pos;
  int32_t smoothed;
  uint32_t alpha_q16;
  uint16_t stable_count;
  bool primed;
  bool stable;
  int32_t last_delta;
} GcFilter;

