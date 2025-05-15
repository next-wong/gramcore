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

