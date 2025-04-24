#include "ui_format.h"

#include <stdio.h>

#include "defaults.h"

void format_mass_grams(int32_t mass_mg, char* buffer, uint32_t buffer_size) {
  if (buffer == NULL || buffer_size == 0u) {
    return;
  }

  const int64_t magnitude =
      mass_mg < 0 ? -(int64_t)mass_mg : (int64_t)mass_mg;
  if (magnitude > (int64_t)GC_MASS_DISPLAY_LIMIT_MG) {
    snprintf(buffer, buffer_size, "OL");
    return;
  }

  const char* sign = mass_mg < 0 ? "-" : "";
  const long grams = (long)(magnitude / 1000);
  const long hundredths = (long)((magnitude % 1000) / 10);
  snprintf(buffer, buffer_size, "%s%ld.%02ld", sign, grams, hundredths);
}

void format_duration(uint32_t seconds, char* buffer, uint32_t buffer_size) {
  if (buffer == NULL || buffer_size == 0u) {
    return;
  }
  const uint32_t hours = seconds / 3600u;
  const uint32_t minutes = (seconds % 3600u) / 60u;
  const uint32_t secs = seconds % 60u;
  if (hours > 0u) {
    snprintf(buffer, buffer_size, "%lu:%02lu:%02lu", (unsigned long)hours,
             (unsigned long)minutes, (unsigned long)secs);
  } else {
    snprintf(buffer, buffer_size, "%02lu:%02lu", (unsigned long)minutes,
             (unsigned long)secs);
  }
}
