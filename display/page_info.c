#include "ui_pages.h"

#include <stdio.h>

#include "ui_format.h"

static int append_line(GcCanvas* canvas, int y, const char* text) {
  gfx_text(canvas, 0, y, text, 1);
  return y + 7;
}

void page_draw_info(GcCanvas* canvas, const GcMeasurement* measurement,
                    const ScaleSettings* settings, bool link_on,
                    uint32_t now_ms) {
  if (canvas == NULL || measurement == NULL || settings == NULL) {
    return;
  }

  page_text_centered(canvas, 0, "DIAGNOSTICS", 2);

  const char* profile = "NORM";
  if (settings->filter_profile == 0u) {
    profile = "FAST";
  } else if (settings->filter_profile == 2u) {
    profile = "SLOW";
  }

  char line[40];
  char uptime[16];
  int y = 14;

  snprintf(line, sizeof(line), "RAW %ld", (long)measurement->raw);
  y = append_line(canvas, y, line);

  snprintf(line, sizeof(line), "FLT %ld", (long)measurement->filtered_raw);
  y = append_line(canvas, y, line);

  snprintf(line, sizeof(line), "ZERO %ld", (long)measurement->zero_offset);
  y = append_line(canvas, y, line);

  snprintf(line, sizeof(line), "CREEP %s%ld",
           measurement->creep_delta >= 0 ? "+" : "",
           (long)measurement->creep_delta);
  y = append_line(canvas, y, line);

  snprintf(line, sizeof(line), "RATE %luHZ SPS %lu",
           (unsigned long)measurement->sample_rate_hz,
           (unsigned long)measurement->sample_count);
  y = append_line(canvas, y, line);

  snprintf(line, sizeof(line), "CAL %lu FLT %s",
           (unsigned long)settings->mg_per_count_q16, profile);
  y = append_line(canvas, y, line);

  format_duration(now_ms / 1000u, uptime, sizeof(uptime));
  snprintf(line, sizeof(line), "UP %s LNK %s", uptime,
           link_on ? "ON" : "OFF");
  (void)append_line(canvas, y, line);
}
