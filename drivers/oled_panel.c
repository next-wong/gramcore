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

