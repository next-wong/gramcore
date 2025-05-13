#ifndef GC_UI_H
#define GC_UI_H

#include <stdbool.h>
#include <stdint.h>

#include "gfx.h"
#include "history.h"
#include "settings.h"
#include "weight_engine.h"

typedef enum {
  GC_PAGE_WEIGHT = 0,
  GC_PAGE_WAVE = 1,
  GC_PAGE_INFO = 2,
  GC_PAGE_COUNT = 3
} GcPage;

typedef struct {
  GcPage page;
  bool hold;
  GcMeasurement frozen;
  GcCanvas canvas;
  bool dirty;
} GcUiState;

void ui_init(GcUiState* ui);
void ui_next_page(GcUiState* ui);
void ui_toggle_hold(GcUiState* ui, const GcMeasurement* live);
void ui_mark_dirty(GcUiState* ui);

void ui_render(GcUiState* ui, const GcMeasurement* live,
               const GcHistory* history, const ScaleSettings* settings,
               bool link_streaming, uint32_t now_ms);

#endif
