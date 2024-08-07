#ifndef GC_SETTINGS_H
#define GC_SETTINGS_H

#include <stdbool.h>
#include <stdint.h>

// Calibration and behavior parameters persisted to internal Flash
typedef struct {
  uint32_t magic;
  uint16_t version;
  uint16_t length;
  uint32_t mg_per_count_q16;
  uint32_t creep_k1_q16;
  uint32_t creep_k2_q16;
