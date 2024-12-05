#ifndef GC_HISTORY_H
#define GC_HISTORY_H

#include <stdint.h>

#include "build_config.h"

typedef struct {
  int32_t samples[GC_HISTORY_DEPTH];
  uint16_t head;
  uint16_t count;
} GcHistory;

// Fill the history with one initial value (used for the display baseline)
void history_reset(GcHistory* history, int32_t fill_value);

void history_push(GcHistory* history, int32_t value);

// age=0 is the newest sample; larger age means older data
int32_t history_at(const GcHistory* history, uint16_t age);

uint16_t history_count(const GcHistory* history);

#endif
