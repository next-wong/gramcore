#ifndef GC_UI_PAGES_H
#define GC_UI_PAGES_H

#include <stdbool.h>
#include <stdint.h>

#include "gfx.h"
#include "history.h"
#include "settings.h"
#include "weight_engine.h"

void page_text_centered(GcCanvas* canvas, int y, const char* text, uint8_t scale);
void page_draw_top_status(GcCanvas* canvas, const GcMeasurement* measurement,
                          bool hold, uint8_t page_index);

void page_draw_weight(GcCanvas* canvas, const GcMeasurement* measurement,
                      const ScaleSettings* settings, bool link_on, bool hold,
                      uint8_t page_index);

void page_draw_wave(GcCanvas* canvas, const GcMeasurement* measurement,
                    const GcHistory* history, bool hold, uint8_t page_index);

void page_draw_info(GcCanvas* canvas, const GcMeasurement* measurement,
                    const ScaleSettings* settings, bool link_on,
                    uint32_t now_ms);

#endif
