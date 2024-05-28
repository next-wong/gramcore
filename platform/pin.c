#include "pin.h"

void pin_configure(GcPin pin, GcPinMode mode) {
  GPIO_InitTypeDef cfg;
  cfg.GPIO_Pin = pin.mask;
  cfg.GPIO_Speed = GPIO_Speed_10MHz;

  switch (mode) {
    case GC_PIN_FLOAT_INPUT:
      cfg.GPIO_Mode = GPIO_Mode_IN_FLOATING;
      break;
    case GC_PIN_PULLUP_INPUT:
      cfg.GPIO_Mode = GPIO_Mode_IPU;
      break;
    case GC_PIN_PULLDOWN_INPUT:
