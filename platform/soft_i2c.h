#ifndef GC_SOFT_I2C_H
#define GC_SOFT_I2C_H

#include <stdbool.h>
#include <stdint.h>

#include "pin.h"

typedef struct {
  GcPin scl;
  GcPin sda;
} GcSoftI2c;

