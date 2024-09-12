#include "loadcell.h"

#include "board_pins.h"
#include "timebase.h"

#define GC_LOADCELL_BIT_DELAY_US 1u

void loadcell_init(void) {
  // Pull SCLK low so the chip enters normal operating mode
  pin_configure(PIN_LOADCELL_SCK, GC_PIN_PUSH_PULL);
  pin_write(PIN_LOADCELL_SCK, 0);
  pin_configure(PIN_LOADCELL_DOUT, GC_PIN_FLOAT_INPUT);
}

bool loadcell_ready(void) {
  // DOUT low indicates a conversion is complete
  return pin_read(PIN_LOADCELL_DOUT) == 0;
}

bool loadcell_read_raw(int32_t* raw_value) {
  if (raw_value == 0 || !loadcell_ready()) {
    return false;
  }

  uint32_t bits = 0;
  for (int i = 0; i < 24; ++i) {
    pin_write(PIN_LOADCELL_SCK, 1);
    time_delay_us(GC_LOADCELL_BIT_DELAY_US);
    bits = (bits << 1) | (uint32_t)(pin_read(PIN_LOADCELL_DOUT) ? 1u : 0u);
    pin_write(PIN_LOADCELL_SCK, 0);
    time_delay_us(GC_LOADCELL_BIT_DELAY_US);
  }

  // The 25th pulse selects channel A, gain 128 for the next conversion
  pin_write(PIN_LOADCELL_SCK, 1);
  time_delay_us(GC_LOADCELL_BIT_DELAY_US);
  pin_write(PIN_LOADCELL_SCK, 0);
  time_delay_us(GC_LOADCELL_BIT_DELAY_US);

  if ((bits & 0x00800000u) != 0u) {
    bits |= 0xFF000000u;
  }
  *raw_value = (int32_t)bits;
  return true;
}
