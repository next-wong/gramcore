#include "weight_engine.h"

#include <stddef.h>
#include <string.h>

#include "build_config.h"
#include "defaults.h"

static uint32_t alpha_for_profile(uint8_t profile) {
  switch (profile) {
    case 0:
      return GC_FILTER_ALPHA_FAST_Q16;
    case 2:
      return GC_FILTER_ALPHA_SLOW_Q16;
    case 1:
    default:
      return GC_FILTER_ALPHA_NORMAL_Q16;
  }
}

static int32_t raw_to_mg(const GcWeightEngine* engine, int32_t raw_delta) {
  const int64_t scaled = (int64_t)raw_delta * (int64_t)engine->mg_per_count_q16;
  return (int32_t)(scaled >> 16);
}

