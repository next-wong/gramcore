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

void soft_i2c_init(GcSoftI2c* bus, GcPin scl, GcPin sda) {
  bus->scl = scl;
  bus->sda = sda;
  pin_configure(scl, GC_PIN_OPEN_DRAIN);
  pin_configure(sda, GC_PIN_OPEN_DRAIN);
  pin_write(scl, 1);
  pin_write(sda, 1);
}

void soft_i2c_start(GcSoftI2c* bus) {
  pin_write(bus->sda, 1);
  pin_write(bus->scl, 1);
  i2c_delay();
  pin_write(bus->sda, 0);
  i2c_delay();
  pin_write(bus->scl, 0);
  i2c_delay();
}

void soft_i2c_stop(GcSoftI2c* bus) {
  pin_write(bus->sda, 0);
  i2c_delay();
  pin_write(bus->scl, 1);
  i2c_delay();
  pin_write(bus->sda, 1);
  i2c_delay();
}

bool soft_i2c_write_byte(GcSoftI2c* bus, uint8_t value) {
  for (int bit = 7; bit >= 0; --bit) {
    write_bit(bus, (uint8_t)((value >> bit) & 1u));
  }

  // Read the ACK bit on the 9th clock
  pin_write(bus->sda, 1);
  i2c_delay();
  pin_write(bus->scl, 1);
  i2c_delay();
  const bool acked = pin_read(bus->sda) == 0;
  pin_write(bus->scl, 0);
  i2c_delay();
  return acked;
}
