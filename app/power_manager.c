#include "power_manager.h"

#include "board.h"
#include "defaults.h"

static uint32_t g_last_activity_ms = 0;
static uint32_t g_power_key_down_ms = 0;
static bool g_power_key_down = false;

void power_manager_init(uint32_t now_ms) {
  g_last_activity_ms = now_ms;
  g_power_key_down = false;
  g_power_key_down_ms = 0;
}

void power_manager_touch(uint32_t now_ms) {
  g_last_activity_ms = now_ms;
}

bool power_manager_should_shutdown(uint32_t now_ms) {
  if (board_power_key_pressed()) {
    if (!g_power_key_down) {
      g_power_key_down = true;
      g_power_key_down_ms = now_ms;
    } else if ((now_ms - g_power_key_down_ms) >= GC_POWER_KEY_HOLD_MS) {
      return true;
    }
  } else {
    g_power_key_down = false;
  }

  if (GC_AUTO_OFF_MS > 0u &&
      (now_ms - g_last_activity_ms) >= GC_AUTO_OFF_MS) {
    return true;
  }
  return false;
}
