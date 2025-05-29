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
    format_mass_grams(measurement->mass_mg, mass_text, sizeof(mass_text));
  }

  const uint8_t large_scale = 3;
  const int text_width = gfx_text_width(mass_text, large_scale);
  int text_x = 106 - text_width;
  if (text_x < 0) {
    text_x = 0;
  }
  gfx_text(canvas, text_x, 18, mass_text, large_scale);

  if (measurement->primed && !measurement->sensor_bad) {
    gfx_text(canvas, 110, 31, "G", 2);
  }

  const char* profile = "NORM";
  if (settings->filter_profile == 0u) {
    profile = "FAST";
  } else if (settings->filter_profile == 2u) {
    profile = "SLOW";
  }

  char footer[32];
  snprintf(footer, sizeof(footer), "FLT:%s  LINK:%s", profile,
           link_on ? "ON" : "OFF");
  gfx_text(canvas, 0, 56, footer, 1);

  const char* tag = NULL;
  if (measurement->sensor_bad) {
    tag = "SENSOR FAULT";
  } else if (!measurement->primed) {
    tag = "WARMING UP";
  } else if (hold) {
    tag = "DISPLAY HOLD";
  } else if (measurement->auto_zero) {
    tag = "AUTO ZERO";
  } else if (measurement->user_tare) {
    tag = "TARE";
  }

  if (tag != NULL) {
    const int width = gfx_text_width(tag, 1);
    int x = (GC_GFX_WIDTH - width) / 2;
    if (x < 0) {
      x = 0;
    }
    gfx_text(canvas, x, 45, tag, 1);
  }
}
