#ifndef GC_SOFT_I2C_H
#define GC_SOFT_I2C_H

#include <stdbool.h>
#include <stdint.h>

#include "pin.h"

typedef struct {
  GcPin scl;
  GcPin sda;
} GcSoftI2c;

void soft_i2c_init(GcSoftI2c* bus, GcPin scl, GcPin sda);
void soft_i2c_start(GcSoftI2c* bus);
void soft_i2c_stop(GcSoftI2c* bus);
bool soft_i2c_write_byte(GcSoftI2c* bus, uint8_t value);

#endif
