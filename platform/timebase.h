#ifndef GC_TIMEBASE_H
#define GC_TIMEBASE_H

#include <stdint.h>

// Initialize the 1ms system tick and short delay interface
void timebase_init(void);

// Milliseconds elapsed since timebase_init (accumulated in the TIM2 interrupt)
uint32_t time_millis(void);

void time_delay_us(uint32_t microseconds);
void time_delay_ms(uint32_t milliseconds);

#endif
