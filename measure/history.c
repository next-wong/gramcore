#include "history.h"

#include <stddef.h>

void history_reset(GcHistory* history, int32_t fill_value) {
  if (history == NULL) {
    return;
  }
  for (uint32_t i = 0; i < GC_HISTORY_DEPTH; ++i) {
    history->samples[i] = fill_value;
  }
  history->head = 0;
  history->count = GC_HISTORY_DEPTH;
}

void history_push(GcHistory* history, int32_t value) {
  if (history == NULL) {
    return;
  }
  history->samples[history->head] = value;
  history->head = (uint16_t)((history->head + 1u) % GC_HISTORY_DEPTH);
  if (history->count < GC_HISTORY_DEPTH) {
    ++history->count;
  }
}

int32_t history_at(const GcHistory* history, uint16_t age) {
  if (history == NULL || history->count == 0u) {
    return 0;
  }
  if (age >= history->count) {
    age = (uint16_t)(history->count - 1u);
  }
  const uint16_t index =
      (uint16_t)((history->head + GC_HISTORY_DEPTH - 1u - age) %
                 GC_HISTORY_DEPTH);
  return history->samples[index];
}

uint16_t history_count(const GcHistory* history) {
  return history == NULL ? 0u : history->count;
}
