#include "soft_i2c.h"

#include "timebase.h"

#define GC_I2C_HALF_DELAY_US 2u

static void i2c_delay(void) {
  time_delay_us(GC_I2C_HALF_DELAY_US);
}

