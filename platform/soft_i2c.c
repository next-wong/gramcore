#include "soft_i2c.h"

#include "timebase.h"

#define GC_I2C_HALF_DELAY_US 2u

static void i2c_delay(void) {
  time_delay_us(GC_I2C_HALF_DELAY_US);
}

static void write_bit(GcSoftI2c* bus, uint8_t bit) {
  pin_write(bus->sda, bit ? 1 : 0);
  i2c_delay();
  pin_write(bus->scl, 1);
  i2c_delay();
  pin_write(bus->scl, 0);
  i2c_delay();
}

