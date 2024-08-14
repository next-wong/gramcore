#include "settings.h"

#include <stddef.h>
#include <string.h>

#include "build_config.h"
#include "defaults.h"
#include "flash_kv.h"

#define GC_SETTINGS_MAGIC 0x47435331u  // 'GCS1'
#define GC_SETTINGS_VERSION 1u

typedef char gc_settings_word_check[(sizeof(ScaleSettings) % 4u == 0u) ? 1 : -1];

