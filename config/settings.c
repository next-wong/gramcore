#include "settings.h"

#include <stddef.h>
#include <string.h>

#include "build_config.h"
#include "defaults.h"
#include "flash_kv.h"

#define GC_SETTINGS_MAGIC 0x47435331u  // 'GCS1'
#define GC_SETTINGS_VERSION 1u

typedef char gc_settings_word_check[(sizeof(ScaleSettings) % 4u == 0u) ? 1 : -1];

static uint32_t crc32_bytes(const uint8_t* data, uint32_t length) {
  uint32_t crc = 0xFFFFFFFFu;
  for (uint32_t i = 0; i < length; ++i) {
    crc ^= data[i];
    for (uint8_t bit = 0; bit < 8u; ++bit) {
      const uint32_t mask = (uint32_t)(-(int32_t)(crc & 1u));
      crc = (crc >> 1) ^ (0xEDB88320u & mask);
    }
  }
  return ~crc;
}

static bool calibration_sane(uint32_t mg_per_count_q16) {
  // In Q16, allow about 0.015 mg/count to 30 mg/count
  return mg_per_count_q16 >= 1000u && mg_per_count_q16 <= 2000000u;
}

void settings_fill_defaults(ScaleSettings* settings) {
  if (settings == NULL) {
    return;
  }
  memset(settings, 0, sizeof(*settings));
  settings->magic = GC_SETTINGS_MAGIC;
  settings->version = GC_SETTINGS_VERSION;
  settings->length = (uint16_t)sizeof(*settings);
  settings->mg_per_count_q16 = GC_DEFAULT_MG_PER_COUNT_Q16;
  settings->creep_k1_q16 = GC_DEFAULT_CREEP_K1_Q16;
  settings->creep_k2_q16 = GC_DEFAULT_CREEP_K2_Q16;
  settings->creep_alpha1_q16 = GC_DEFAULT_CREEP_ALPHA1_Q16;
  settings->creep_alpha2_q16 = GC_DEFAULT_CREEP_ALPHA2_Q16;
  settings->filter_profile = GC_DEFAULT_FILTER_PROFILE;
  settings->stream_enabled = GC_DEFAULT_STREAM_ENABLED;
}

uint32_t settings_compute_crc(const ScaleSettings* settings) {
  if (settings == NULL) {
    return 0;
  }
  return crc32_bytes((const uint8_t*)settings,
                     (uint32_t)offsetof(ScaleSettings, crc32));
}

bool settings_is_valid(const ScaleSettings* settings) {
  if (settings == NULL) {
    return false;
  }
  if (settings->magic != GC_SETTINGS_MAGIC) {
    return false;
  }
  if (settings->version != GC_SETTINGS_VERSION) {
    return false;
  }
  if (settings->length != (uint16_t)sizeof(*settings)) {
    return false;
  }
  if (settings->filter_profile >= 3u) {
    return false;
  }
  if (settings->stream_enabled > 1u) {
    return false;
  }
  if (!calibration_sane(settings->mg_per_count_q16)) {
    return false;
  }
  return settings->crc32 == settings_compute_crc(settings);
}

bool settings_load(ScaleSettings* settings) {
  if (settings == NULL) {
    return false;
  }

  ScaleSettings stored;
  memcpy(&stored, (const void*)GC_SETTINGS_FLASH_ADDR, sizeof(stored));
  if (settings_is_valid(&stored)) {
    *settings = stored;
    return true;
  }

  settings_fill_defaults(settings);
  settings->crc32 = settings_compute_crc(settings);
  return false;
}

bool settings_save(ScaleSettings* settings) {
  if (settings == NULL) {
    return false;
  }
  settings->magic = GC_SETTINGS_MAGIC;
  settings->version = GC_SETTINGS_VERSION;
  settings->length = (uint16_t)sizeof(*settings);
  settings->reserved[0] = 0;
  settings->reserved[1] = 0;
  if (!calibration_sane(settings->mg_per_count_q16)) {
    return false;
  }
  if (settings->filter_profile >= 3u) {
    settings->filter_profile = GC_DEFAULT_FILTER_PROFILE;
  }
  if (settings->stream_enabled > 1u) {
    settings->stream_enabled = 0;
  }
  settings->crc32 = settings_compute_crc(settings);

  if (sizeof(ScaleSettings) > GC_SETTINGS_FLASH_MAX_BYTES) {
    return false;
  }
  return flash_kv_write_block(GC_SETTINGS_FLASH_ADDR, settings,
                              (uint32_t)sizeof(*settings));
}
