#include "key_matrix.h"

#include "board_pins.h"
#include "timebase.h"

#define GC_KEY_DEBOUNCE_SCANS 2u

static uint16_t g_stable = 0;
static uint16_t g_reported = 0;
static uint16_t g_candidate = 0;
static uint8_t g_same_count = 0;

