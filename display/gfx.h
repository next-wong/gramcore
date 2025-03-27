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

