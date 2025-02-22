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

