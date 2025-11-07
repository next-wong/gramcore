# Software Architecture

## Layered Structure

The project is divided into 10 top-level directories, with dependencies pointing from the application layer to the platform layer:

```text
app/        application flow, key actions, power policy
  ├── display/    canvas, font, three pages, UI state
  ├── measure/    filtering, creep, zero tracking, history, and measurement engine
  ├── link/       protocol encoding/decoding, serial link
  ├── config/     parameter structures and Flash access
  ├── drivers/    ADC, OLED, keypad
  └── platform/   GPIO, timebase, software I2C, serial, Flash writing
board/      board-level pins and initialization
```

## Startup Sequence

1. `main()` sets the interrupt priority grouping, then calls `board_init()` to enable peripheral clocks, hold power, and configure the status LED and power key.
2. `timebase_init()` calls the SDK delay initialization and configures TIM2 to generate a 1ms interrupt.
3. `scale_app_init()`:
   - Reads parameters from Flash; if validation fails, uses defaults and writes them back;
   - Initializes the measurement engine, HX711 driver, OLED, UI, keypad, and USART2;
   - Registers link command callbacks;
   - Initializes power management and the periodic timers.
4. The main loop continuously calls `scale_app_step()`, using cooperative scheduling with no blocking delays.

## Main Loop Scheduling

