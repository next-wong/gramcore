#ifndef GC_LOADCELL_H
#define GC_LOADCELL_H

#include <stdbool.h>
#include <stdint.h>

// HX711-compatible two-wire load-cell ADC driver (SCLK / DOUT)
void loadcell_init(void);
bool loadcell_ready(void);
bool loadcell_read_raw(int32_t* raw_value);

#endif
