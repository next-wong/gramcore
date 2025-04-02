#ifndef GC_GFX_H
#define GC_GFX_H

#include <stdbool.h>
#include <stdint.h>

#define GC_GFX_WIDTH 128
#define GC_GFX_HEIGHT 64
#define GC_GFX_PAGES (GC_GFX_HEIGHT / 8)

typedef struct {
  uint8_t pages[GC_GFX_PAGES][GC_GFX_WIDTH];
} GcCanvas;

void gfx_clear(GcCanvas* canvas);
void gfx_pixel(GcCanvas* canvas, int x, int y, bool on);
void gfx_fill_rect(GcCanvas* canvas, int x, int y, int width, int height,
                   bool on);
void gfx_hline(GcCanvas* canvas, int x, int y, int width, bool on);
void gfx_vline(GcCanvas* canvas, int x, int y, int height, bool on);
void gfx_line(GcCanvas* canvas, int x0, int y0, int x1, int y1, bool on);

// 3x5 bitmap text, scale is the integer magnification factor
void gfx_text(GcCanvas* canvas, int x, int y, const char* text, uint8_t scale);
int gfx_text_width(const char* text, uint8_t scale);

void gfx_present(const GcCanvas* canvas);

#endif
