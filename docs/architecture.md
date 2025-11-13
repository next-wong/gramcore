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

Each iteration performs the following in order:

1. Checks whether the HX711 DOUT is pulled low; if ready, reads one 24-bit raw value and feeds it to the measurement engine.
2. Scans the matrix keypad every 10ms and handles newly pressed keys.
3. Processes command frames received over the serial port and sends responses.
4. Checks sensor health every 200ms, flagging `sensor_bad` on timeout.
5. If the data stream is enabled and 100ms has elapsed, sends one telemetry frame.
6. Redraws the OLED when the interface dirty flag is set or the 120ms refresh period has elapsed.
7. Toggles the status LED every 500ms.
8. Checks for a long press of the power key and the auto power-off condition; if satisfied, cuts the power latch and stays in an infinite loop.

## Measurement Pipeline

```text
Raw ADC (raw)
  └─ creep model feed + correction
       └─ corrected value (corrected = raw + delta)
            └─ median filter (3 points)
                 └─ adaptive exponential smoothing
                      └─ zero tracking
                           ├─ subtract zero -> gross_raw
                           └─ calibration conversion -> mass_mg
                                └─ history buffer -> waveform page / telemetry
```

### Median + Adaptive Exponential Smoothing

- Takes the median of the last 3 inputs first to suppress single-point spikes.
- The smoothing factor is determined by the filter preset: FAST=1/2, NORM=1/8, SLOW=1/32 (Q16 fixed point).
- When the deviation between the input and the smoothed value exceeds `GC_FILTER_JUMP_COUNTS`, it temporarily switches to a larger factor (1/4) to improve loading/unloading response speed, while clearing the stability counter.
- After a number of consecutive deviations smaller than `GC_FILTER_STABLE_TOL_COUNTS`, `stable=true` is determined.

### Creep Model

- Maintains two lag states `lag1` and `lag2` with different time constants, tracking the raw value with Q16 coefficients.
- The compensation amount is `delta = (raw - lag1) * k1 + (raw - lag2) * k2`, both using 64-bit intermediate results to avoid overflow.
- The parameters are stored in Flash, can be modified via `config/defaults.h`, or adjusted through calibration-related commands.

### Zero Tracking

- On zeroing, the current smoothed raw value is recorded as `zero_offset` and `user_tare` is set.
- When unloaded and stable, if the gross raw value is within `GC_ZERO_TRACK_BAND_COUNTS`, after holding for a certain number of consecutive times it slowly approaches the current value at a rate of 1/64, thereby absorbing zero drift.
- When the load exceeds the band or the reading becomes unstable, tracking stops immediately and the counter is cleared.

## Parameter Storage

`ScaleSettings` is defined in `config/settings.h` and stored at internal Flash address `0x0800FC00`:

- Magic number `0x47435331` (`GCS1`)
- Version number and structure length
- `mg_per_count_q16` calibration coefficient
- 4 creep parameters (Q16)
- Filter preset and data stream switch
- CRC32 of the front part of the structure

When saving, it first unlocks Flash, erases the parameter page, writes word by word, and then locks. When reading, if any of magic/version/length/range or CRC fails, it falls back to the default parameters.

## Interface State

`GcUiState` holds the current page, hold flag, frozen snapshot, and canvas. The weight page displays large digits and status labels; the waveform page automatically scales and draws a polyline from the 128 points in the history buffer and marks the zero line with a dashed line; the diagnostics page displays raw value, filtered value, zero, creep amount, sample rate, sample count, calibration coefficient, and uptime.

## Extension Points

- New sensor: implement a driver with the same interface as `loadcell.h` and replace `drivers/loadcell.c`.
- New page: add a page drawing function in `display/` and register it in `ui.c` and `GcPage`.
- New link command: add a message type in `link/protocol.h`, dispatch it in `serial_link.c`, and add the callback in `scale_app.c`.
- New filtering strategy: replace `measure/filters.c`; the measurement engine does not need to know the internal implementation.
