#include "zero_tracker.h"

#include <stddef.h>

#include "defaults.h"

void zero_tracker_reset(GcZeroTracker* tracker, int32_t baseline) {
  if (tracker == NULL) {
    return;
  }
  tracker->zero_offset = baseline;
  tracker->settle_samples = 0;
  tracker->user_tare = false;
  tracker->auto_active = false;
}

void zero_tracker_set_zero(GcZeroTracker* tracker, int32_t filtered_raw) {
  if (tracker == NULL) {
    return;
  }
  tracker->zero_offset = filtered_raw;
  tracker->settle_samples = 0;
  tracker->user_tare = true;
  tracker->auto_active = false;
}

int32_t zero_tracker_track(GcZeroTracker* tracker, int32_t filtered_raw,
                           bool stable) {
  if (tracker == NULL) {
    return filtered_raw;
  }

  int32_t gross = filtered_raw - tracker->zero_offset;
  const int32_t magnitude = gross < 0 ? -gross : gross;

  if (stable && magnitude <= GC_ZERO_TRACK_BAND_COUNTS) {
    if (tracker->settle_samples < GC_ZERO_TRACK_HOLD_SAMPLES) {
      ++tracker->settle_samples;
    }
    if (tracker->settle_samples >= GC_ZERO_TRACK_HOLD_SAMPLES) {
      const int32_t drift = filtered_raw - tracker->zero_offset;
      tracker->zero_offset += drift >> GC_ZERO_TRACK_ALPHA_SHIFT;
      tracker->auto_active = true;
    } else {
      tracker->auto_active = false;
    }
  } else {
    tracker->settle_samples = 0;
    tracker->auto_active = false;
  }

  gross = filtered_raw - tracker->zero_offset;
  return gross;
}
