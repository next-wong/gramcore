#include "font_small.h"

#define GC_GLYPH(r0, r1, r2, r3, r4)                                          \
  ((uint16_t)((r0) | ((r1) << 3) | ((r2) << 6) | ((r3) << 9) | ((r4) << 12)))

