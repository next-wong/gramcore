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
}

void gfx_pixel(GcCanvas* canvas, int x, int y, bool on) {
  if (canvas == NULL || x < 0 || x >= GC_GFX_WIDTH || y < 0 ||
      y >= GC_GFX_HEIGHT) {
    return;
  }
  uint8_t* byte = &canvas->pages[y >> 3][x];
  const uint8_t mask = (uint8_t)(1u << (y & 7));
  if (on) {
    *byte |= mask;
  } else {
    *byte &= (uint8_t)(~mask);
  }
}

