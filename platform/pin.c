#include "pin.h"

void pin_configure(GcPin pin, GcPinMode mode) {
  GPIO_InitTypeDef cfg;
  cfg.GPIO_Pin = pin.mask;
  cfg.GPIO_Speed = GPIO_Speed_10MHz;

