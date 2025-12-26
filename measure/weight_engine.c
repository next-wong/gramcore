#include "weight_engine.h"

#include <stddef.h>
#include <string.h>

#include "build_config.h"
#include "defaults.h"

static uint32_t alpha_for_profile(uint8_t profile) {
  switch (profile) {
    case 0:
      return GC_FILTER_ALPHA_FAST_Q16;
    case 2:
      return GC_FILTER_ALPHA_SLOW_Q16;
    case 1:
    default:
      return GC_FILTER_ALPHA_NORMAL_Q16;
  }
}

static int32_t raw_to_mg(const GcWeightEngine* engine, int32_t raw_delta) {
  const int64_t scaled = (int64_t)raw_delta * (int64_t)engine->mg_per_count_q16;
  return (int32_t)(scaled >> 16);
}

void engine_configure(GcWeightEngine* engine, const ScaleSettings* settings) {
  if (engine == NULL || settings == NULL) {
    return;
  }
  engine->mg_per_count_q16 = settings->mg_per_count_q16;
  engine->profile = settings->filter_profile;
  filter_set_alpha(&engine->filter, alpha_for_profile(settings->filter_profile));
  creep_model_configure(&engine->creep, settings->creep_k1_q16,
                        settings->creep_k2_q16, settings->creep_alpha1_q16,
                        settings->creep_alpha2_q16);
}

void engine_init(GcWeightEngine* engine, const ScaleSettings* settings) {
  if (engine == NULL) {
    return;
  }
  memset(engine, 0, sizeof(*engine));
  engine->sample_interval_ms = 100u;
  engine->warmup_left = GC_WARMUP_SAMPLES;
  if (settings != NULL) {
    engine_configure(engine, settings);
    filter_reset(&engine->filter, alpha_for_profile(settings->filter_profile));
  } else {
    filter_reset(&engine->filter, GC_FILTER_ALPHA_NORMAL_Q16);
  }
  zero_tracker_reset(&engine->zero, 0);
  history_reset(&engine->history, 0);
}

bool engine_process_raw(GcWeightEngine* engine, int32_t raw, uint32_t now_ms) {
  if (engine == NULL) {
    return false;
  }

  if (engine->total_samples > 0u) {
    const uint32_t interval = now_ms - engine->last_sample_ms;
    if (interval > 0u && interval < 2000u) {
      engine->sample_interval_ms =
          (engine->sample_interval_ms * 7u + interval) / 8u;
    }
  }
  engine->last_sample_ms = now_ms;
  ++engine->total_samples;

  engine->state.raw = raw;
  engine->state.sensor_bad = false;

  creep_model_feed(&engine->creep, raw);
  const int32_t creep_delta = creep_model_correction(&engine->creep, raw);
  const int32_t corrected = raw + creep_delta;
  engine->state.creep_delta = creep_delta;
  engine->state.corrected_raw = corrected;

  bool stable = false;
  const int32_t filtered = filter_push(&engine->filter, corrected, &stable);
  engine->state.filtered_raw = filtered;
  engine->state.stable = stable;

  if (!engine->state.primed) {
    if (engine->warmup_left > 0u) {
      --engine->warmup_left;
      return false;
    }
    zero_tracker_reset(&engine->zero, filtered);
    history_reset(&engine->history, 0);
    engine->state.gross_raw = 0;
    engine->state.zero_offset = filtered;
    engine->state.mass_mg = 0;
    engine->state.sample_count = 1u;
    engine->state.auto_zero = false;
    engine->state.user_tare = false;
    engine->state.primed = true;
    return true;
  }

  const int32_t gross = zero_tracker_track(&engine->zero, filtered, stable);
  engine->state.gross_raw = gross;
  engine->state.zero_offset = engine->zero.zero_offset;
  engine->state.mass_mg = raw_to_mg(engine, gross);
  engine->state.auto_zero = engine->zero.auto_active;
  engine->state.user_tare = engine->zero.user_tare;
  ++engine->state.sample_count;
  engine->state.sample_rate_hz =
      engine->sample_interval_ms > 0u ? 1000u / engine->sample_interval_ms : 0u;
  if (engine->state.sample_rate_hz > 200u) {
    engine->state.sample_rate_hz = 200u;
  }
  history_push(&engine->history, engine->state.mass_mg);
  return true;
}

void engine_tare(GcWeightEngine* engine) {
  if (engine == NULL || !engine->state.primed) {
    return;
  }
  zero_tracker_set_zero(&engine->zero, engine->filter.smoothed);
  engine->state.gross_raw = 0;
  engine->state.zero_offset = engine->zero.zero_offset;
  engine->state.mass_mg = 0;
  engine->state.auto_zero = false;
  engine->state.user_tare = true;
  history_reset(&engine->history, 0);
}

void engine_check_health(GcWeightEngine* engine, uint32_t now_ms) {
  if (engine == NULL) {
    return;
  }
  if (engine->last_sample_ms == 0u) {
    if (now_ms > GC_SENSOR_STALE_MS) {
      engine->state.sensor_bad = true;
    }
  } else if ((now_ms - engine->last_sample_ms) > GC_SENSOR_STALE_MS) {
    engine->state.sensor_bad = true;
  }
}

const GcMeasurement* engine_measurement(const GcWeightEngine* engine) {
  return engine == NULL ? NULL : &engine->state;
}

const GcHistory* engine_history(const GcWeightEngine* engine) {
  return engine == NULL ? NULL : &engine->history;
}
