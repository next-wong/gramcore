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

