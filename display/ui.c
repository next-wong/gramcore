#include "ui.h"

#include <stddef.h>
#include <string.h>

#include "ui_pages.h"

void ui_init(GcUiState* ui) {
  if (ui == NULL) {
    return;
  }
  memset(ui, 0, sizeof(*ui));
  ui->page = GC_PAGE_WEIGHT;
  ui->hold = false;
  ui->dirty = true;
  gfx_clear(&ui->canvas);
}

void ui_next_page(GcUiState* ui) {
  if (ui == NULL) {
    return;
  }
  ui->page = (GcPage)(((uint32_t)ui->page + 1u) % (uint32_t)GC_PAGE_COUNT);
  ui->dirty = true;
}

void ui_toggle_hold(GcUiState* ui, const GcMeasurement* live) {
  if (ui == NULL) {
    return;
  }
  if (!ui->hold) {
    if (live != NULL) {
      ui->frozen = *live;
    }
    ui->hold = true;
  } else {
    ui->hold = false;
  }
  ui->dirty = true;
}

void ui_mark_dirty(GcUiState* ui) {
  if (ui != NULL) {
    ui->dirty = true;
  }
}

void ui_render(GcUiState* ui, const GcMeasurement* live,
               const GcHistory* history, const ScaleSettings* settings,
               bool link_streaming, uint32_t now_ms) {
  if (ui == NULL || live == NULL || settings == NULL) {
    return;
  }

  const GcMeasurement* shown = ui->hold ? &ui->frozen : live;
  gfx_clear(&ui->canvas);

  switch (ui->page) {
    case GC_PAGE_WAVE:
      page_draw_wave(&ui->canvas, shown, history, ui->hold,
                     (uint8_t)ui->page);
      break;
    case GC_PAGE_INFO:
      page_draw_info(&ui->canvas, shown, settings, link_streaming, now_ms);
      break;
    case GC_PAGE_WEIGHT:
    default:
      page_draw_weight(&ui->canvas, shown, settings, link_streaming, ui->hold,
                       (uint8_t)ui->page);
      break;
  }

  gfx_present(&ui->canvas);
  ui->dirty = false;
}
