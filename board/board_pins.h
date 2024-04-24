#ifndef GC_BOARD_PINS_H
#define GC_BOARD_PINS_H

#include "pin.h"

// Load-cell ADC (HX711-compatible two-wire timing)
#define PIN_LOADCELL_SCK ((GcPin){GPIOB, GPIO_Pin_8})
#define PIN_LOADCELL_DOUT ((GcPin){GPIOB, GPIO_Pin_9})

// OLED software I2C
#define PIN_OLED_SCL ((GcPin){GPIOA, GPIO_Pin_5})
#define PIN_OLED_SDA ((GcPin){GPIOA, GPIO_Pin_7})

// 4x4 matrix keypad: rows are open-drain outputs, columns are pulled-up inputs
#define PIN_KEY_ROW_1 ((GcPin){GPIOB, GPIO_Pin_14})
#define PIN_KEY_ROW_2 ((GcPin){GPIOB, GPIO_Pin_13})
#define PIN_KEY_ROW_3 ((GcPin){GPIOB, GPIO_Pin_12})
#define PIN_KEY_ROW_4 ((GcPin){GPIOB, GPIO_Pin_11})

#define PIN_KEY_COL_1 ((GcPin){GPIOB, GPIO_Pin_15})
#define PIN_KEY_COL_2 ((GcPin){GPIOA, GPIO_Pin_8})
#define PIN_KEY_COL_3 ((GcPin){GPIOA, GPIO_Pin_9})
#define PIN_KEY_COL_4 ((GcPin){GPIOA, GPIO_Pin_10})

