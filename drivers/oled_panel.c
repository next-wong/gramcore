#include "oled_panel.h"

#include "board_pins.h"
#include "soft_i2c.h"
#include "timebase.h"

#define GC_OLED_I2C_ADDR 0x78u  // 7-bit address 0x3C shifted left by one
#define GC_OLED_CTRL_CMD 0x00u
#define GC_OLED_CTRL_DATA 0x40u

static GcSoftI2c g_oled_bus;

static void oled_write_cmd(uint8_t command) {
  soft_i2c_start(&g_oled_bus);
  soft_i2c_write_byte(&g_oled_bus, GC_OLED_I2C_ADDR);
  soft_i2c_write_byte(&g_oled_bus, GC_OLED_CTRL_CMD);
  soft_i2c_write_byte(&g_oled_bus, command);
  soft_i2c_stop(&g_oled_bus);
}

static void oled_write_cmd2(uint8_t command, uint8_t arg) {
  soft_i2c_start(&g_oled_bus);
  soft_i2c_write_byte(&g_oled_bus, GC_OLED_I2C_ADDR);
  soft_i2c_write_byte(&g_oled_bus, GC_OLED_CTRL_CMD);
  soft_i2c_write_byte(&g_oled_bus, command);
  soft_i2c_write_byte(&g_oled_bus, arg);
  soft_i2c_stop(&g_oled_bus);
}

static void oled_write_data(const uint8_t* data, uint32_t length) {
  soft_i2c_start(&g_oled_bus);
  soft_i2c_write_byte(&g_oled_bus, GC_OLED_I2C_ADDR);
  soft_i2c_write_byte(&g_oled_bus, GC_OLED_CTRL_DATA);
  for (uint32_t i = 0; i < length; ++i) {
    soft_i2c_write_byte(&g_oled_bus, data[i]);
  }
  soft_i2c_stop(&g_oled_bus);
}

void oled_init(void) {
  soft_i2c_init(&g_oled_bus, PIN_OLED_SCL, PIN_OLED_SDA);
  time_delay_ms(20);

  oled_write_cmd(0xAE);          // Display off
  oled_write_cmd2(0xD5, 0x80);   // Display clock
  oled_write_cmd2(0xA8, 0x3F);   // 64-row multiplex
  oled_write_cmd2(0xD3, 0x00);   // Display offset
  oled_write_cmd(0x40);          // Start line
  oled_write_cmd2(0x8D, 0x14);   // Internal charge pump
  oled_write_cmd2(0x20, 0x02);   // Page addressing mode, positioned with 0xB0/0x00/0x10
  oled_write_cmd(0xA1);          // Segment remap (left-right)
  oled_write_cmd(0xC8);          // COM scan direction (top-bottom)
  oled_write_cmd2(0xDA, 0x12);   // COM pin configuration
  oled_write_cmd2(0x81, 0xCF);   // Contrast
  oled_write_cmd2(0xD9, 0xF1);   // Pre-charge period
  oled_write_cmd2(0xDB, 0x40);   // VCOMH
  oled_write_cmd(0xA4);          // Resume display from RAM
  oled_write_cmd(0xA6);          // Normal display
  oled_write_cmd(0xAF);          // Display on
  time_delay_ms(50);
}

void oled_write_frame(const uint8_t* framebuffer) {
  if (framebuffer == 0) {
    return;
  }

  for (uint8_t page = 0; page < 8u; ++page) {
    soft_i2c_start(&g_oled_bus);
    soft_i2c_write_byte(&g_oled_bus, GC_OLED_I2C_ADDR);
    soft_i2c_write_byte(&g_oled_bus, GC_OLED_CTRL_CMD);
    soft_i2c_write_byte(&g_oled_bus, (uint8_t)(0xB0u | page));
    soft_i2c_write_byte(&g_oled_bus, 0x00u);
    soft_i2c_write_byte(&g_oled_bus, 0x10u);
    soft_i2c_stop(&g_oled_bus);

    oled_write_data(framebuffer + (uint32_t)page * 128u, 128u);
  }
}
