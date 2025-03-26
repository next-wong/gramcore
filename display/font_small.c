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
    GC_GLYPH(0, 0, 0, 0, 2),  // 46 .
    GC_GLYPH(1, 1, 2, 4, 4),  // 47 /
    GC_GLYPH(7, 5, 5, 5, 7),  // 48 0
    GC_GLYPH(2, 6, 2, 2, 7),  // 49 1
    GC_GLYPH(7, 1, 7, 4, 7),  // 50 2
    GC_GLYPH(7, 1, 7, 1, 7),  // 51 3
    GC_GLYPH(5, 5, 7, 1, 1),  // 52 4
    GC_GLYPH(7, 4, 7, 1, 7),  // 53 5
    GC_GLYPH(7, 4, 7, 5, 7),  // 54 6
    GC_GLYPH(7, 1, 1, 2, 2),  // 55 7
    GC_GLYPH(7, 5, 7, 5, 7),  // 56 8
    GC_GLYPH(7, 5, 7, 1, 7),  // 57 9
    GC_GLYPH(0, 2, 0, 2, 0),  // 58 :
    GC_GLYPH(0, 2, 0, 2, 4),  // 59 ;
    GC_GLYPH(1, 2, 4, 2, 1),  // 60 <
    GC_GLYPH(0, 7, 0, 7, 0),  // 61 =
    GC_GLYPH(4, 2, 1, 2, 4),  // 62 >
    GC_GLYPH(7, 1, 3, 0, 2),  // 63 ?
    GC_GLYPH(2, 5, 7, 4, 3),  // 64 @
    GC_GLYPH(2, 5, 7, 5, 5),  // 65 A
    GC_GLYPH(6, 5, 6, 5, 6),  // 66 B
    GC_GLYPH(3, 4, 4, 4, 3),  // 67 C
    GC_GLYPH(6, 5, 5, 5, 6),  // 68 D
    GC_GLYPH(7, 4, 6, 4, 7),  // 69 E
    GC_GLYPH(7, 4, 6, 4, 4),  // 70 F
    GC_GLYPH(3, 4, 5, 5, 3),  // 71 G
    GC_GLYPH(5, 5, 7, 5, 5),  // 72 H
    GC_GLYPH(7, 2, 2, 2, 7),  // 73 I
    GC_GLYPH(1, 1, 1, 5, 2),  // 74 J
    GC_GLYPH(5, 5, 6, 5, 5),  // 75 K
    GC_GLYPH(4, 4, 4, 4, 7),  // 76 L
    GC_GLYPH(5, 7, 7, 5, 5),  // 77 M
    GC_GLYPH(6, 5, 5, 5, 5),  // 78 N
    GC_GLYPH(7, 5, 5, 5, 7),  // 79 O
    GC_GLYPH(7, 5, 7, 4, 4),  // 80 P
    GC_GLYPH(7, 5, 5, 7, 1),  // 81 Q
    GC_GLYPH(6, 5, 6, 5, 5),  // 82 R
    GC_GLYPH(3, 4, 2, 1, 6),  // 83 S
    GC_GLYPH(7, 2, 2, 2, 2),  // 84 T
    GC_GLYPH(5, 5, 5, 5, 7),  // 85 U
    GC_GLYPH(5, 5, 5, 5, 2),  // 86 V
    GC_GLYPH(5, 5, 7, 7, 5),  // 87 W
    GC_GLYPH(5, 5, 2, 5, 5),  // 88 X
    GC_GLYPH(5, 5, 2, 2, 2),  // 89 Y
    GC_GLYPH(7, 1, 2, 4, 7),  // 90 Z
    GC_GLYPH(3, 2, 2, 2, 3),  // 91 [
    GC_GLYPH(4, 4, 2, 1, 1),  // 92 backslash
    GC_GLYPH(6, 2, 2, 2, 6),  // 93 ]
    GC_GLYPH(2, 5, 0, 0, 0),  // 94 ^
    GC_GLYPH(0, 0, 0, 0, 7),  // 95 _
};

uint16_t font_small_glyph(char c) {
  unsigned char code = (unsigned char)c;
  if (code >= 'a' && code <= 'z') {
    code = (unsigned char)(code - ('a' - 'A'));
  }
  int index = (int)code - 32;
  if (index < 0 || index >= 64) {
    index = '?' - 32;
  }
  return kGlyphs[index];
}
