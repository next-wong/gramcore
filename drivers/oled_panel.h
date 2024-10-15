#ifndef GC_OLED_PANEL_H
#define GC_OLED_PANEL_H

#include <stdint.h>

// SSD1306 128x64 OLED with software I2C interface
void oled_init(void);

// Write an 8-page x 128-byte monochrome framebuffer
void oled_write_frame(const uint8_t* framebuffer);

#endif
