#include "oled_panel.h"

#include "board_pins.h"
#include "soft_i2c.h"
#include "timebase.h"

#define GC_OLED_I2C_ADDR 0x78u  // 7-bit address 0x3C shifted left by one
#define GC_OLED_CTRL_CMD 0x00u
#define GC_OLED_CTRL_DATA 0x40u

