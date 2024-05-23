#ifndef GC_PIN_H
#define GC_PIN_H

#include <stdint.h>

#include "ch32v10x.h"

// Lightweight GPIO descriptor: port pointer + pin mask
typedef struct {
  GPIO_TypeDef* port;
  uint16_t mask;
} GcPin;

typedef enum {
  GC_PIN_FLOAT_INPUT = 0,
  GC_PIN_PULLUP_INPUT,
  GC_PIN_PULLDOWN_INPUT,
  GC_PIN_PUSH_PULL,
  GC_PIN_OPEN_DRAIN
} GcPinMode;

