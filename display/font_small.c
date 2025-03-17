#include "font_small.h"

#define GC_GLYPH(r0, r1, r2, r3, r4)                                          \
  ((uint16_t)((r0) | ((r1) << 3) | ((r2) << 6) | ((r3) << 9) | ((r4) << 12)))

// Bitmap font for ASCII 32..95
static const uint16_t kGlyphs[64] = {
    GC_GLYPH(0, 0, 0, 0, 0),  // 32 space
    GC_GLYPH(2, 2, 2, 0, 2),  // 33 !
    GC_GLYPH(5, 5, 0, 0, 0),  // 34 "
    GC_GLYPH(5, 7, 5, 7, 5),  // 35 #
    GC_GLYPH(2, 7, 6, 3, 2),  // 36 $
    GC_GLYPH(5, 1, 2, 4, 5),  // 37 %
