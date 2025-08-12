#ifndef GC_SERIAL_LINK_H
#define GC_SERIAL_LINK_H

#include <stdbool.h>
#include <stdint.h>

#include "settings.h"
#include "weight_engine.h"

// Host command callbacks, implemented by the application layer
typedef struct {
  void (*cmd_tare)(void);
  void (*cmd_stream)(uint8_t enabled);
  void (*cmd_profile)(uint8_t profile);
  uint8_t (*cmd_get_settings)(uint8_t* payload, uint8_t* length);
  uint8_t (*cmd_set_scale)(uint32_t mg_per_count_q16);
} GcLinkHooks;

void link_init(const GcLinkHooks* hooks);
void link_poll(void);

void link_send_telemetry(const GcMeasurement* measurement,
                         const ScaleSettings* settings, bool hold);

#endif
