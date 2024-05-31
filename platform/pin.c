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
      cfg.GPIO_Mode = GPIO_Mode_IPD;
      break;
    case GC_PIN_PUSH_PULL:
      cfg.GPIO_Mode = GPIO_Mode_Out_PP;
      break;
    case GC_PIN_OPEN_DRAIN:
    default:
      cfg.GPIO_Mode = GPIO_Mode_Out_OD;
      break;
  }
  GPIO_Init(pin.port, &cfg);
}

void pin_write(GcPin pin, int high) {
  if (high) {
    GPIO_SetBits(pin.port, pin.mask);
  } else {
    GPIO_ResetBits(pin.port, pin.mask);
  }
}

int pin_read(GcPin pin) {
  return GPIO_ReadInputDataBit(pin.port, pin.mask) == Bit_SET ? 1 : 0;
}

void pin_toggle(GcPin pin) {
  const int level = GPIO_ReadOutputDataBit(pin.port, pin.mask) == Bit_SET ? 1 : 0;
  pin_write(pin, level ? 0 : 1);
}
