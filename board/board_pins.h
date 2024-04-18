#ifndef GC_BOARD_PINS_H
#define GC_BOARD_PINS_H

#include "pin.h"

// Load-cell ADC (HX711-compatible two-wire timing)
#define PIN_LOADCELL_SCK ((GcPin){GPIOB, GPIO_Pin_8})
#define PIN_LOADCELL_DOUT ((GcPin){GPIOB, GPIO_Pin_9})

