#ifndef GC_UI_FORMAT_H
#define GC_UI_FORMAT_H

#include <stdint.h>

// Format a milligram value as grams with two decimals, e.g. 1234 -> "1.23"
void format_mass_grams(int32_t mass_mg, char* buffer, uint32_t buffer_size);

// Format seconds as MM:SS or HH:MM:SS
void format_duration(uint32_t seconds, char* buffer, uint32_t buffer_size);

#endif
