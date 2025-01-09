#ifndef GC_ZERO_TRACKER_H
#define GC_ZERO_TRACKER_H

#include <stdbool.h>
#include <stdint.h>

// Tare zeroing + slow zero tracking under no load
typedef struct {
  int32_t zero_offset;
  uint16_t settle_samples;
  bool user_tare;
  bool auto_active;
} GcZeroTracker;

