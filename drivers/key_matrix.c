#include "key_matrix.h"

#include "board_pins.h"
#include "timebase.h"

#define GC_KEY_DEBOUNCE_SCANS 2u

static uint16_t g_stable = 0;
static uint16_t g_reported = 0;
static uint16_t g_candidate = 0;
static uint8_t g_same_count = 0;

static uint16_t scan_rows(void) {
  const GcPin rows[4] = {PIN_KEY_ROW_1, PIN_KEY_ROW_2, PIN_KEY_ROW_3,
                         PIN_KEY_ROW_4};
  const GcPin cols[4] = {PIN_KEY_COL_1, PIN_KEY_COL_2, PIN_KEY_COL_3,
                         PIN_KEY_COL_4};

  uint16_t raw = 0;
  for (int row = 0; row < 4; ++row) {
    for (int release = 0; release < 4; ++release) {
      pin_write(rows[release], 1);
    }
    pin_write(rows[row], 0);
    time_delay_us(5);

    for (int col = 0; col < 4; ++col) {
      if (pin_read(cols[col]) == 0) {
        raw |= (uint16_t)(1u << (row * 4 + col));
      }
    }
    pin_write(rows[row], 1);
    time_delay_us(5);
  }
  return raw;
}

void key_matrix_init(void) {
  const GcPin rows[4] = {PIN_KEY_ROW_1, PIN_KEY_ROW_2, PIN_KEY_ROW_3,
                         PIN_KEY_ROW_4};
  const GcPin cols[4] = {PIN_KEY_COL_1, PIN_KEY_COL_2, PIN_KEY_COL_3,
                         PIN_KEY_COL_4};

  for (int i = 0; i < 4; ++i) {
    pin_configure(rows[i], GC_PIN_OPEN_DRAIN);
    pin_write(rows[i], 1);
    pin_configure(cols[i], GC_PIN_PULLUP_INPUT);
  }
  g_stable = 0;
  g_reported = 0;
  g_candidate = 0;
  g_same_count = 0;
}

uint16_t key_matrix_poll(void) {
  const uint16_t raw = scan_rows();
  if (raw == g_candidate) {
    if (g_same_count < GC_KEY_DEBOUNCE_SCANS) {
      ++g_same_count;
    }
    if (g_same_count >= GC_KEY_DEBOUNCE_SCANS && raw != g_stable) {
      g_stable = raw;
      g_same_count = 0;
    }
  } else {
    g_candidate = raw;
    g_same_count = 0;
  }

  const uint16_t pressed = (uint16_t)(g_stable & ~g_reported);
  g_reported = g_stable;
  return pressed;
}

uint16_t key_matrix_held(void) {
  return g_stable;
}
