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

void gfx_fill_rect(GcCanvas* canvas, int x, int y, int width, int height,
                   bool on) {
  if (canvas == NULL || width <= 0 || height <= 0) {
    return;
  }
  for (int py = y; py < y + height; ++py) {
    for (int px = x; px < x + width; ++px) {
      gfx_pixel(canvas, px, py, on);
    }
  }
}

void gfx_hline(GcCanvas* canvas, int x, int y, int width, bool on) {
  gfx_fill_rect(canvas, x, y, width, 1, on);
}

void gfx_vline(GcCanvas* canvas, int x, int y, int height, bool on) {
  gfx_fill_rect(canvas, x, y, 1, height, on);
}

void gfx_line(GcCanvas* canvas, int x0, int y0, int x1, int y1, bool on) {
  int dx = x1 - x0;
  int dy = y1 - y0;
  const int step_x = dx >= 0 ? 1 : -1;
  const int step_y = dy >= 0 ? 1 : -1;
  if (dx < 0) {
    dx = -dx;
  }
  if (dy < 0) {
    dy = -dy;
  }

  int err = dx - dy;
  for (;;) {
    gfx_pixel(canvas, x0, y0, on);
    if (x0 == x1 && y0 == y1) {
      break;
    }
    const int e2 = err * 2;
    if (e2 > -dy) {
      err -= dy;
      x0 += step_x;
    }
    if (e2 < dx) {
      err += dx;
      y0 += step_y;
    }
  }
}

int gfx_text_width(const char* text, uint8_t scale) {
  if (text == NULL || scale == 0u) {
    return 0;
  }
  int length = 0;
  while (text[length] != '\0') {
    ++length;
  }
  return length * (GC_FONT_WIDTH + 1) * (int)scale;
}

void gfx_text(GcCanvas* canvas, int x, int y, const char* text, uint8_t scale) {
  if (canvas == NULL || text == NULL || scale == 0u) {
    return;
  }
  const int advance = (GC_FONT_WIDTH + 1) * (int)scale;
  int cursor = x;
  while (*text != '\0') {
    const uint16_t glyph = font_small_glyph(*text);
    for (int row = 0; row < GC_FONT_HEIGHT; ++row) {
      const uint8_t bits = (uint8_t)((glyph >> (row * 3)) & 0x07u);
      for (int col = 0; col < GC_FONT_WIDTH; ++col) {
        if ((bits & (1u << (GC_FONT_WIDTH - 1 - col))) != 0u) {
          gfx_fill_rect(canvas, cursor + col * (int)scale,
                        y + row * (int)scale, (int)scale, (int)scale, true);
        }
      }
    }
    cursor += advance;
    ++text;
  }
}

void gfx_present(const GcCanvas* canvas) {
  if (canvas != NULL) {
    oled_write_frame(&canvas->pages[0][0]);
  }
}
