#ifndef GC_WEIGHT_ENGINE_H
#define GC_WEIGHT_ENGINE_H

#include <stdbool.h>
#include <stdint.h>

#include "creep_model.h"
#include "filters.h"
#include "history.h"
#include "settings.h"
#include "zero_tracker.h"

typedef struct {
  int32_t raw;
  int32_t corrected_raw;
  int32_t filtered_raw;
  int32_t creep_delta;
  int32_t gross_raw;
  int32_t zero_offset;
  int32_t mass_mg;
  uint32_t sample_count;
  uint32_t sample_rate_hz;
  bool primed;
  bool stable;
  bool auto_zero;
  bool user_tare;
  bool sensor_bad;
} GcMeasurement;

typedef struct {
  GcCreepModel creep;
  GcFilter filter;
  GcZeroTracker zero;
  GcHistory history;
  GcMeasurement state;
  uint32_t mg_per_count_q16;
  uint8_t profile;
  uint32_t last_sample_ms;
  uint32_t sample_interval_ms;
  uint32_t warmup_left;
  uint32_t total_samples;
} GcWeightEngine;

void engine_init(GcWeightEngine* engine, const ScaleSettings* settings);
void engine_configure(GcWeightEngine* engine, const ScaleSettings* settings);

// Feed one raw ADC sample; returns true when the displayed value is updated
bool engine_process_raw(GcWeightEngine* engine, int32_t raw, uint32_t now_ms);

void engine_tare(GcWeightEngine* engine);
void engine_check_health(GcWeightEngine* engine, uint32_t now_ms);

const GcMeasurement* engine_measurement(const GcWeightEngine* engine);
const GcHistory* engine_history(const GcWeightEngine* engine);

#endif
