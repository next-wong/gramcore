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

void zero_tracker_reset(GcZeroTracker* tracker, int32_t baseline);
void zero_tracker_set_zero(GcZeroTracker* tracker, int32_t filtered_raw);

// Returns the gross raw counts after subtracting the zero offset
int32_t zero_tracker_track(GcZeroTracker* tracker, int32_t filtered_raw,
                           bool stable);

#endif
