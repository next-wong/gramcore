#include "ui_pages.h"

#include <stdio.h>

#include "ui_format.h"

static int append_line(GcCanvas* canvas, int y, const char* text) {
  gfx_text(canvas, 0, y, text, 1);
  return y + 7;
}

