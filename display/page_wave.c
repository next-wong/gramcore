#include "ui_pages.h"

#include <stddef.h>
#include <stdio.h>

#include "ui_format.h"

void page_draw_wave(GcCanvas* canvas, const GcMeasurement* measurement,
                    const GcHistory* history, bool hold, uint8_t page_index) {
  if (canvas == NULL || measurement == NULL) {
    return;
  }

  page_draw_top_status(canvas, measurement, hold, page_index);

  const uint16_t count = history_count(history);
  if (history == NULL || count < 2u) {
    page_text_centered(canvas, 28, "NO DATA", 2);
    return;
  }

  int32_t vmin = history_at(history, 0);
  int32_t vmax = vmin;
  for (uint16_t age = 1u; age < count; ++age) {
    const int32_t value = history_at(history, age);
    if (value < vmin) {
      vmin = value;
    }
    if (value > vmax) {
      vmax = value;
    }
  }
  if (vmax == vmin) {
    vmax = vmin + 1;
  }
  const int64_t span = (int64_t)vmax - (int64_t)vmin;

  const int graph_top = 8;
  const int graph_height = 32;

  // Dashed line marks the zero level
  if (vmin < 0 && vmax > 0) {
    const int zero_y =
        graph_top +
        (int)(((int64_t)vmax * (graph_height - 1)) / span);
    for (int x = 0; x < GC_GFX_WIDTH; x += 4) {
      gfx_pixel(canvas, x, zero_y, true);
      gfx_pixel(canvas, x + 1, zero_y, true);
    }
  }

  int prev_x = -1;
  int prev_y = -1;
  for (uint16_t i = 0; i < count; ++i) {
    const uint16_t age = (uint16_t)(count - 1u - i);
    const int32_t value = history_at(history, age);
    const int x = (int)((int32_t)i * (GC_GFX_WIDTH - 1) / (count - 1u));
    const int y =
        graph_top +
        (int)(((int64_t)(vmax - value) * (graph_height - 1)) / span);
    if (prev_x >= 0) {
      gfx_line(canvas, prev_x, prev_y, x, y, true);
    } else {
      gfx_pixel(canvas, x, y, true);
    }
    prev_x = x;
    prev_y = y;
  }

  char current_text[16];
  if (measurement->primed && !measurement->sensor_bad) {
    format_mass_grams(measurement->mass_mg, current_text, sizeof(current_text));
  } else {
    snprintf(current_text, sizeof(current_text), "----.--");
  }
  gfx_text(canvas, 0, 43, current_text, 2);
  const int value_width = gfx_text_width(current_text, 2);
  if (measurement->primed && !measurement->sensor_bad) {
    gfx_text(canvas, value_width + 2, 43, "G", 2);
  }

  char min_text[16];
  char max_text[16];
  format_mass_grams(vmin, min_text, sizeof(min_text));
  format_mass_grams(vmax, max_text, sizeof(max_text));
  char range_text[40];
  snprintf(range_text, sizeof(range_text), "MN %s MX %s", min_text, max_text);
  gfx_text(canvas, 0, 57, range_text, 1);
}
