#ifndef GC_PIN_H
#define GC_PIN_H

#include <stdint.h>

#include "ch32v10x.h"

// Lightweight GPIO descriptor: port pointer + pin mask
typedef struct {
  GPIO_TypeDef* port;
  uint16_t mask;
} GcPin;

