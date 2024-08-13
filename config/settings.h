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
  uint32_t creep_alpha1_q16;
  uint32_t creep_alpha2_q16;
  uint8_t filter_profile;
  uint8_t stream_enabled;
  uint8_t reserved[2];
  uint32_t crc32;
} ScaleSettings;

void settings_fill_defaults(ScaleSettings* settings);
uint32_t settings_compute_crc(const ScaleSettings* settings);
bool settings_is_valid(const ScaleSettings* settings);

// Load from Flash; on validation failure, fill defaults and return false
bool settings_load(ScaleSettings* settings);

// Write to Flash (failure leaves the in-memory parameters unchanged)
bool settings_save(ScaleSettings* settings);

#endif
