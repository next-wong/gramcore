#include "ui_pages.h"

#include <stdio.h>

void page_text_centered(GcCanvas* canvas, int y, const char* text, uint8_t scale) {
  if (canvas == NULL || text == NULL) {
    return;
  }
  const int width = gfx_text_width(text, scale);
  int x = (GC_GFX_WIDTH - width) / 2;
  if (x < 0) {
    x = 0;
  }
  gfx_text(canvas, x, y, text, scale);
}

void page_draw_top_status(GcCanvas* canvas, const GcMeasurement* measurement,
                          bool hold, uint8_t page_index) {
  if (canvas == NULL || measurement == NULL) {
    return;
  }

  const char* left = "NET";
  if (measurement->sensor_bad) {
    left = "NOADC";
  } else if (!measurement->primed) {
    left = "INIT";
  } else if (measurement->user_tare) {
    left = "TARE";
  }
  gfx_text(canvas, 0, 0, left, 1);

  if (measurement->primed && !measurement->sensor_bad) {
    gfx_text(canvas, 52, 0, measurement->stable ? "STABLE" : "MOVE", 1);
  }

  char right[8];
  if (hold) {
    snprintf(right, sizeof(right), "HOLD");
  } else {
    snprintf(right, sizeof(right), "%u/3", (unsigned)(page_index + 1u));
  }
  const int right_width = gfx_text_width(right, 1);
  int right_x = GC_GFX_WIDTH - right_width;
  if (right_x < 0) {
    right_x = 0;
  }
  gfx_text(canvas, right_x, 0, right, 1);
}
