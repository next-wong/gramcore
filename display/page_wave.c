#include "ui_pages.h"

#include <stddef.h>
#include <stdio.h>

#include "ui_format.h"

void page_draw_wave(GcCanvas* canvas, const GcMeasurement* measurement,
                    const GcHistory* history, bool hold, uint8_t page_index) {
  if (canvas == NULL || measurement == NULL) {
    return;
  }

