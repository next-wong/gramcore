#include "power_manager.h"

#include "board.h"
#include "defaults.h"

static uint32_t g_last_activity_ms = 0;
static uint32_t g_power_key_down_ms = 0;
static bool g_power_key_down = false;

