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

