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

