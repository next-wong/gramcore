# GramCore

A self-made strain-gauge electronic scale firmware based on the CH32V103C8T6. The project implements weighing sampling, digital filtering, creep compensation, zero tracking, OLED interface, keypad interaction, parameter storage, and a PC data link from scratch. The code is organized into 10 functional directories.

## Main Features

- Zero/tare: press `CLR` to immediately set the current reading as the zero point.
- Automatic zero tracking: slowly corrects zero drift when the scale is unloaded and the reading is stable.
- Digital filtering: 3-point median filter + adaptive exponential smoothing, balancing step response and static stability.
- Creep compensation: a dual-time-constant lag model estimates creep and compensates the raw ADC data.
- Interface display: three pages: weight page, waveform page, and diagnostics page.
- PC real-time data: sends binary telemetry frames over USART2, and can receive commands such as zero, filter switching, and calibration.
