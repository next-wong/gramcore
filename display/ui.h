#ifndef GC_UI_H
#define GC_UI_H

#include <stdbool.h>
#include <stdint.h>

#include "gfx.h"
#include "history.h"
#include "settings.h"
#include "weight_engine.h"

typedef enum {
  GC_PAGE_WEIGHT = 0,
  GC_PAGE_WAVE = 1,
  GC_PAGE_INFO = 2,
  GC_PAGE_COUNT = 3
} GcPage;

typedef struct {
  GcPage page;
  bool hold;
  GcMeasurement frozen;
  GcCanvas canvas;
  bool dirty;
} GcUiState;

