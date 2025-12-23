#include "scale_app.h"

#include <stdbool.h>
#include <stdint.h>

#include "board.h"
#include "build_config.h"
#include "defaults.h"
#include "key_matrix.h"
#include "loadcell.h"
#include "oled_panel.h"
#include "power_manager.h"
#include "protocol.h"
#include "serial_link.h"
#include "settings.h"
#include "timebase.h"
#include "uart_port.h"
#include "ui.h"
#include "weight_engine.h"

static ScaleSettings g_settings;
static GcWeightEngine g_engine;
static GcUiState g_ui;

static uint32_t g_last_key_scan_ms = 0;
static uint32_t g_last_ui_render_ms = 0;
static uint32_t g_last_telemetry_ms = 0;
static uint32_t g_last_health_ms = 0;
static uint32_t g_last_led_ms = 0;
static bool g_led_on = false;

static void hook_tare(void) {
  engine_tare(&g_engine);
  ui_mark_dirty(&g_ui);
  power_manager_touch(time_millis());
}

static void hook_stream(uint8_t enabled) {
  g_settings.stream_enabled = enabled ? 1u : 0u;
  ui_mark_dirty(&g_ui);
  power_manager_touch(time_millis());
}

static void hook_profile(uint8_t profile) {
  if (profile >= 3u) {
    return;
  }
  g_settings.filter_profile = profile;
  engine_configure(&g_engine, &g_settings);
  settings_save(&g_settings);
  ui_mark_dirty(&g_ui);
  power_manager_touch(time_millis());
}

static uint8_t hook_get_settings(uint8_t* payload, uint8_t* length) {
  if (payload == NULL || length == NULL) {
    return GC_STATUS_BAD_ARG;
  }
  protocol_put_u32(&payload[0], g_settings.mg_per_count_q16);
  protocol_put_u32(&payload[4], g_settings.creep_k1_q16);
  protocol_put_u32(&payload[8], g_settings.creep_k2_q16);
  protocol_put_u32(&payload[12], g_settings.creep_alpha1_q16);
  protocol_put_u32(&payload[16], g_settings.creep_alpha2_q16);
  payload[20] = g_settings.filter_profile;
  payload[21] = g_settings.stream_enabled;
  *length = 22u;
  return GC_STATUS_OK;
}

static uint8_t hook_set_scale(uint32_t mg_per_count_q16) {
  if (mg_per_count_q16 < 1000u || mg_per_count_q16 > 2000000u) {
    return GC_STATUS_BAD_ARG;
  }
  const uint32_t previous = g_settings.mg_per_count_q16;
  g_settings.mg_per_count_q16 = mg_per_count_q16;
  engine_configure(&g_engine, &g_settings);
  if (!settings_save(&g_settings)) {
    g_settings.mg_per_count_q16 = previous;
    engine_configure(&g_engine, &g_settings);
    return GC_STATUS_STORAGE_ERROR;
  }
  ui_mark_dirty(&g_ui);
  power_manager_touch(time_millis());
  return GC_STATUS_OK;
}

static void handle_keys(uint32_t now_ms) {
  const uint16_t pressed = key_matrix_poll();
  if (pressed == 0u) {
    return;
  }

  power_manager_touch(now_ms);

  if ((pressed & GC_KEY_CLEAR) != 0u) {
    engine_tare(&g_engine);
  }
  if ((pressed & GC_KEY_MODE) != 0u) {
    ui_next_page(&g_ui);
  }
  if ((pressed & GC_KEY_OK) != 0u) {
    ui_toggle_hold(&g_ui, engine_measurement(&g_engine));
  }
  if ((pressed & GC_KEY_SIGN) != 0u) {
    const uint8_t next = (uint8_t)((g_settings.filter_profile + 1u) % 3u);
    g_settings.filter_profile = next;
    engine_configure(&g_engine, &g_settings);
    settings_save(&g_settings);
  }
  if ((pressed & GC_KEY_SET) != 0u) {
    g_settings.stream_enabled = g_settings.stream_enabled != 0u ? 0u : 1u;
  }

  ui_mark_dirty(&g_ui);
}

void scale_app_init(void) {
  if (!settings_load(&g_settings)) {
    settings_save(&g_settings);
  }

  engine_init(&g_engine, &g_settings);
  loadcell_init();
  oled_init();
  ui_init(&g_ui);
  key_matrix_init();
  uart_port_init(GC_LINK_BAUDRATE);

  GcLinkHooks hooks;
  hooks.cmd_tare = hook_tare;
  hooks.cmd_stream = hook_stream;
  hooks.cmd_profile = hook_profile;
  hooks.cmd_get_settings = hook_get_settings;
  hooks.cmd_set_scale = hook_set_scale;
  link_init(&hooks);

  const uint32_t now = time_millis();
  power_manager_init(now);
  g_last_key_scan_ms = now;
  g_last_ui_render_ms = 0;
  g_last_telemetry_ms = now;
  g_last_health_ms = now;
  g_last_led_ms = now;
  g_led_on = false;
  board_status_led_set(false);
}

void scale_app_step(void) {
  const uint32_t now = time_millis();

  int32_t raw_sample = 0;
  if (loadcell_ready() && loadcell_read_raw(&raw_sample)) {
    engine_process_raw(&g_engine, raw_sample, now);
  }

  if ((now - g_last_key_scan_ms) >= GC_KEY_SCAN_INTERVAL_MS) {
    g_last_key_scan_ms = now;
    handle_keys(now);
  }

  link_poll();

  if ((now - g_last_health_ms) >= GC_HEALTH_CHECK_INTERVAL_MS) {
    g_last_health_ms = now;
    engine_check_health(&g_engine, now);
  }

#if GC_FEATURE_TELEMETRY
  if (g_settings.stream_enabled != 0u &&
      (now - g_last_telemetry_ms) >= GC_TELEMETRY_INTERVAL_MS) {
    g_last_telemetry_ms = now;
    link_send_telemetry(engine_measurement(&g_engine), &g_settings, g_ui.hold);
  }
#endif

  if (g_ui.dirty || (now - g_last_ui_render_ms) >= GC_UI_REFRESH_INTERVAL_MS) {
    g_last_ui_render_ms = now;
    ui_render(&g_ui, engine_measurement(&g_engine), engine_history(&g_engine),
              &g_settings, g_settings.stream_enabled != 0u, now);
  }

  if ((now - g_last_led_ms) >= GC_LED_BLINK_INTERVAL_MS) {
    g_last_led_ms = now;
    g_led_on = !g_led_on;
    board_status_led_set(g_led_on);
  }

  if (power_manager_should_shutdown(now)) {
    board_power_cut();
    for (;;) {
    }
  }
}
