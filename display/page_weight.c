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

  page_draw_top_status(canvas, measurement, hold, page_index);

  char mass_text[16];
  if (!measurement->primed) {
    snprintf(mass_text, sizeof(mass_text), "----.--");
  } else if (measurement->sensor_bad) {
    snprintf(mass_text, sizeof(mass_text), "ERROR");
  } else {
