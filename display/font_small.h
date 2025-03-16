#ifndef GC_FONT_SMALL_H
#define GC_FONT_SMALL_H

#include <stdint.h>

#define GC_FONT_WIDTH 3
#define GC_FONT_HEIGHT 5

// Returns a 5-row 3-column glyph: bit2 is the leftmost pixel; row data occupies bits 0..14 in order
uint16_t font_small_glyph(char c);

#endif
