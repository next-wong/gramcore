#include "gfx.h"

#include <stddef.h>
#include <string.h>

#include "font_small.h"
#include "oled_panel.h"

void gfx_clear(GcCanvas* canvas) {
  if (canvas == NULL) {
    return;
  }
  memset(canvas, 0, sizeof(*canvas));
