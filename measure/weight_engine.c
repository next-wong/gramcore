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
