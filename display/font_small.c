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
    GC_GLYPH(2, 5, 2, 5, 3),  // 38 &
    GC_GLYPH(2, 2, 0, 0, 0),  // 39 '
    GC_GLYPH(1, 2, 2, 2, 1),  // 40 (
    GC_GLYPH(4, 2, 2, 2, 4),  // 41 )
    GC_GLYPH(0, 5, 2, 5, 0),  // 42 *
    GC_GLYPH(0, 2, 7, 2, 0),  // 43 +
    GC_GLYPH(0, 0, 0, 2, 4),  // 44 ,
    GC_GLYPH(0, 0, 7, 0, 0),  // 45 -
