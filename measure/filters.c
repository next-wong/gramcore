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

