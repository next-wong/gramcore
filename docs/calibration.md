# Calibration and Usage Instructions

## Default Parameters

The default parameters are defined in `config/defaults.h` and include:

- `GC_DEFAULT_MG_PER_COUNT_Q16`: milligrams per 1 ADC count, Q16 fixed point;
- The creep model's k1/k2 and two tracking coefficients;
- The smoothing factors and jump thresholds of the three filter presets;
- Zero tracking band, hold count, auto power-off time, etc.

On first startup or when Flash parameter validation fails, the firmware writes the default parameters to internal Flash.

## Two-Point Calibration

Prepare two known mass points, for example no load (0 g) and a 100 g weight:

1. Power on the scale and wait for the display warm-up to complete (`INIT` disappears, the top shows `STABLE`).
2. Use the host computer or the interface diagnostics page to record the raw ADC value `raw1` at no load.
3. Place the weight, wait for it to stabilize, and record `raw2`.
4. Run the calibration script:

```sh
python3 tools/calibrate.py --raw1 84210 --mass1 0 --raw2 253010 --mass2 100
```

The script outputs the value of `GC_DEFAULT_MG_PER_COUNT_Q16` and a command frame. If `--port /dev/ttyUSB0` is added, the script directly sends the `0x06` command to write the new coefficient into the device Flash.

5. If only the source-code default value is modified, edit `GC_DEFAULT_MG_PER_COUNT_Q16` in `config/defaults.h`, clear the parameter page or trigger one parameter write, then recompile and flash.

Calculation relationship:

```text
Mass difference (mg) = (mass2_g - mass1_g) * 1000
Q16 coefficient     = mass difference (mg) * 65536 / (raw2 - raw1)
```

The reasonable range is limited to `[1000, 2000000]`, corresponding to about 0.015 ~ 30 mg/count. If it is out of range, check whether the two weighing points are accurate and whether the sensor polarity is reversed.

## Filter Presets and Response Speed

Pressing `+/-` on the keypad cycles through the three presets; the bottom-left corner of the interface shows `FLT:FAST`, `FLT:NORM`, or `FLT:SLOW`:

- FAST: smoothing factor 1/2, suitable for quickly viewing changes, with a larger reading fluctuation;
- NORM: smoothing factor 1/8, the default balanced setting;
- SLOW: smoothing factor 1/32, suitable for static weighing, stable but slower to respond.

Regardless of which preset is selected, when a large change is detected the fast factor of 1/4 is temporarily applied, and it automatically reverts after the change ends.

## Zeroing and Zero Tracking

- Pressing `CLR` sets the current smoothed value as the new zero point; the top-left corner of the interface shows `TARE`.
- When unloaded and stable, if the gross raw counts are within the zero tracking band, the firmware slowly moves the zero toward the current value, and the status line shows `AUTO ZERO`.
- When an object is placed on the scale or the reading fluctuates sharply, tracking stops automatically, so real weight is not mistaken for zero drift.

## Display Hold

Press `OK` to freeze the current display for easy reading; press again to resume. During the hold, sampling, telemetry, and zero tracking continue to work, and the top-right corner of the interface shows `HOLD`.

## Page Switching

Press `MODE` to cycle through the three pages:

1. Weight page: large digits, unit, stable/tare/hold/auto-zero status, filter preset, and link status.
2. Waveform page: an auto-scaled polyline of the most recent 128 weight samples, with zero marked by a dashed line when in range, and the current value and range minimum/maximum shown at the bottom.
3. Diagnostics page: raw value, filtered value, zero, creep amount, sample rate, sample count, calibration coefficient, uptime, and link status.

## Data Stream Switch

- Pressing `SET` toggles the data stream locally; the bottom of the interface shows `LINK:ON` or `LINK:OFF`.
- The host computer can also send the `0x02` command to toggle the data stream, or send `0x05` to query the current parameters.
- When the data stream is enabled, the device sends one 32-byte telemetry frame every 100ms.

## Troubleshooting

| Symptom | What to Check |
| --- | --- |
| Top shows `NOADC`, weight is `ERROR` | Check the HX711 SCK/DOUT wiring, power supply, and whether the sensor is ready |
| Keeps showing `INIT` / `WARMING UP` | Sampling has not reached the warm-up count; check whether DOUT stays high or the wiring is wrong |
| Reading is negative or decreases with load | Sensor A+/A- polarity is reversed, or the two calibration points are in the wrong order |
| Parameters revert to defaults after reboot | Check whether the Flash parameter address `0x0800FC00` is occupied by the program, or whether write protection is enabled |
| No serial data | Confirm PA2/PA3 are cross-connected to the USB-to-serial module with a common ground; the host must first send the data stream enable command |
| SWD debugging unavailable | At startup the firmware uses PA14 as the power latch pin and releases the SWD multiplexing; temporarily modify `board/board.c` for debugging |
