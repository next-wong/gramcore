# Hardware and Wiring

## Pin Assignment

Pins are defined together in `board/board_pins.h`; when changing wiring, only that file needs to be adjusted.

### Weighing ADC (HX711-compatible)

| Signal | CH32V103 Pin | Description |
| --- | --- | --- |
| SCK | PB8 | Push-pull output, idle low |
| DOUT | PB9 | Floating input, low when conversion is complete |

