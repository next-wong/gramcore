#include "board.h"

#include "board_pins.h"
#include "ch32v10x.h"

void board_init(void) {
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO | RCC_APB2Periph_GPIOA |
                             RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC,
                         ENABLE);

  // PA14 is used as the power hold pin; release the SWD pin multiplexing first
  GPIO_PinRemapConfig(GPIO_Remap_SWJ_Disable, ENABLE);

  pin_configure(PIN_POWER_HOLD_A, GC_PIN_PUSH_PULL);
  pin_write(PIN_POWER_HOLD_A, 1);
  pin_configure(PIN_POWER_HOLD_B, GC_PIN_PUSH_PULL);
  pin_write(PIN_POWER_HOLD_B, 1);

  pin_configure(PIN_POWER_KEY, GC_PIN_PULLDOWN_INPUT);
  pin_configure(PIN_STATUS_LED, GC_PIN_PUSH_PULL);
  pin_write(PIN_STATUS_LED, 0);
}

void board_power_cut(void) {
  pin_write(PIN_POWER_HOLD_A, 0);
  pin_write(PIN_POWER_HOLD_B, 0);
  pin_write(PIN_STATUS_LED, 0);
}

void board_status_led_set(bool on) {
  pin_write(PIN_STATUS_LED, on ? 1 : 0);
}

bool board_power_key_pressed(void) {
  return pin_read(PIN_POWER_KEY) != 0;
}
