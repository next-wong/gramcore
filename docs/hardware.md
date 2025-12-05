# Hardware and Wiring

## Pin Assignment

Pins are defined together in `board/board_pins.h`; when changing wiring, only that file needs to be adjusted.

### Weighing ADC (HX711-compatible)

| Signal | CH32V103 Pin | Description |
| --- | --- | --- |
| SCK | PB8 | Push-pull output, idle low |
| DOUT | PB9 | Floating input, low when conversion is complete |

After initialization, 24 bits of data are read continuously; the 25th clock pulse selects channel A, gain 128 for the next conversion.

### OLED (SSD1306 128x64, I2C)

| Signal | CH32V103 Pin | Description |
| --- | --- | --- |
| SCL | PA5 | Open-drain output, requires external pull-up |
| SDA | PA7 | Open-drain output, requires external pull-up |

The default 7-bit address is `0x3C`. The driver uses software I2C and does not occupy the hardware I2C peripheral.

### 4x4 Matrix Keypad

| Pin | Connection |
| --- | --- |
| PB14 | Row 1 |
| PB13 | Row 2 |
| PB12 | Row 3 |
| PB11 | Row 4 |
| PB15 | Column 1 |
| PA8 | Column 2 |
| PA9 | Column 3 |
| PA10 | Column 4 |

Key layout:

```text
1    2    3    SET
4    5    6    MODE
7    8    9    OK
+/-  0    .    CLR
```

Row lines are configured as open-drain outputs and scanned by pulling each row low in turn; column lines are configured as pull-up inputs, and a detected low level indicates that the key at that intersection is pressed.

### PC Link (USART2)

| Signal | CH32V103 Pin | Connection to USB-to-Serial Module |
| --- | --- | --- |
| TX | PA2 | Connect to module RX |
| RX | PA3 | Connect to module TX |
| GND | GND | Common ground |

Default 115200 baud, 8 data bits, 1 stop bit, no parity. Do not connect 5V logic directly to MCU pins; the module must use 3.3V logic levels.

### Power and Status

| Signal | Pin | Description |
| --- | --- | --- |
| Power key | PA0 | Pull-down input, high when pressed; long press of about 1.5 seconds powers off |
| Power latch A | PA14 | Push-pull output, high holds power |
| Power latch B | PB7 | Push-pull output, high holds power |
| Status LED | PC13 | Push-pull output, toggles every 500ms |

Note: PA14 is also the SWD debug pin. `board_init()` calls `GPIO_PinRemapConfig(GPIO_Remap_SWJ_Disable, ENABLE)` to release this pin for the power latch, so SWD debugging is unavailable after the firmware starts. For in-circuit debugging, temporarily comment out that line and rewire the power hold pin.

## Power Management Behavior

- After power-on, `board_init()` immediately drives PA14 and PB7 high to maintain battery power.
- On shutdown, `board_power_cut()` drives both hold pins low and turns off the status LED.
- The auto power-off time is 300 seconds, triggered when there is no key activity or link command read/write.
- The power key must be held continuously for about 1.5 seconds to power off, to avoid accidental presses.

## Sensor Notes

- The HX711 requires some settling time after power-on or recovery from power loss; the firmware discards a number of samples (`GC_WARMUP_SAMPLES`) before displaying normally.
- If the reading remains unchanged for a long time or times out, the interface shows `NOADC`, and the telemetry flag bit carries `sensor_bad`.
- For the four-wire load cell connection (E+, E-, A+, A-), follow the instructions of the module you selected; this project does not cover analog front-end hardware design.
