#ifndef GC_BOARD_H
#define GC_BOARD_H

#include <stdbool.h>

// Clock, debug port release, power latch, status LED and power key
void board_init(void);
void board_power_cut(void);
void board_status_led_set(bool on);
bool board_power_key_pressed(void);

#endif
