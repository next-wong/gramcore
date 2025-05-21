#include "ui_pages.h"

#include <stdio.h>
#include <string.h>

#include "ui_format.h"

void page_draw_weight(GcCanvas* canvas, const GcMeasurement* measurement,
                      const ScaleSettings* settings, bool link_on, bool hold,
                      uint8_t page_index) {
  if (canvas == NULL || measurement == NULL || settings == NULL) {
    return;
  }

