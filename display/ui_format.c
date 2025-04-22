#include "ui_format.h"

#include <stdio.h>

#include "defaults.h"

void format_mass_grams(int32_t mass_mg, char* buffer, uint32_t buffer_size) {
  if (buffer == NULL || buffer_size == 0u) {
    return;
  }

