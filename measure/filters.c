#include "filters.h"

#include <stddef.h>
#include <string.h>

#include "defaults.h"

static int32_t median_of_window(const int32_t* values, uint8_t count) {
  if (count == 0u) {
    return 0;
  }
  if (count == 1u) {
    return values[0];
  }
  if (count == 2u) {
    return (int32_t)(((int64_t)values[0] + values[1]) / 2);
  }

  int32_t a = values[0];
  int32_t b = values[1];
  int32_t c = values[2];
  if (a > b) {
    const int32_t t = a;
    a = b;
    b = t;
  }
  if (b > c) {
    const int32_t t = b;
    b = c;
    c = t;
  }
  if (a > b) {
    b = a;
  }
  return b;
}

void filter_reset(GcFilter* filter, uint32_t alpha_q16) {
  if (filter == NULL) {
    return;
  }
  memset(filter, 0, sizeof(*filter));
  filter->alpha_q16 = alpha_q16;
}

void filter_set_alpha(GcFilter* filter, uint32_t alpha_q16) {
  if (filter == NULL) {
    return;
  }
  filter->alpha_q16 = alpha_q16;
}

int32_t filter_push(GcFilter* filter, int32_t sample, bool* out_stable) {
  if (filter == NULL) {
    if (out_stable != NULL) {
      *out_stable = false;
    }
    return sample;
  }

  filter->median_window[filter->median_pos] = sample;
  filter->median_pos = (uint8_t)((filter->median_pos + 1u) % 3u);
  if (filter->median_count < 3u) {
    ++filter->median_count;
  }
  const int32_t median =
      median_of_window(filter->median_window, filter->median_count);

  if (!filter->primed) {
    filter->primed = true;
    filter->smoothed = median;
    filter->last_delta = 0;
    filter->stable_count = 0;
    filter->stable = false;
    if (out_stable != NULL) {
      *out_stable = false;
    }
    return filter->smoothed;
  }

  const int32_t delta = median - filter->smoothed;
  const int32_t magnitude = delta < 0 ? -delta : delta;
  filter->last_delta = delta;

  uint32_t alpha = filter->alpha_q16;
  if (magnitude > GC_FILTER_JUMP_COUNTS) {
    alpha = GC_FILTER_JUMP_ALPHA_Q16;
    filter->stable_count = 0;
  }

  const int32_t step = (int32_t)(((int64_t)delta * alpha) >> 16);
  filter->smoothed += step;

  if (magnitude <= GC_FILTER_STABLE_TOL_COUNTS) {
    if (filter->stable_count < 0xFFFFu) {
      ++filter->stable_count;
    }
  } else {
    filter->stable_count = 0;
  }

  filter->stable = filter->stable_count >= GC_FILTER_STABLE_SAMPLE_COUNT;
  if (out_stable != NULL) {
    *out_stable = filter->stable;
  }
  return filter->smoothed;
}
