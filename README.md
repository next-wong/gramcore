# GramCore

A self-made strain-gauge electronic scale firmware based on the CH32V103C8T6. The project implements weighing sampling, digital filtering, creep compensation, zero tracking, OLED interface, keypad interaction, parameter storage, and a PC data link from scratch. The code is organized into 10 functional directories.

## Main Features

- Zero/tare: press `CLR` to immediately set the current reading as the zero point.
- Automatic zero tracking: slowly corrects zero drift when the scale is unloaded and the reading is stable.
- Digital filtering: 3-point median filter + adaptive exponential smoothing, balancing step response and static stability.
- Creep compensation: a dual-time-constant lag model estimates creep and compensates the raw ADC data.
- Interface display: three pages: weight page, waveform page, and diagnostics page.
- PC real-time data: sends binary telemetry frames over USART2, and can receive commands such as zero, filter switching, and calibration.
- Parameter storage: calibration coefficients, filter presets, etc. are stored in internal Flash, protected by magic number, length, and CRC32 checks.
- Auto power-off: cuts the power latch after about 5 minutes without key or link activity; long-pressing the power key also turns the device off.
- Status indication: PC13 LED heartbeat blink; the top of the OLED shows status such as stable, tare, hold, and sensor fault.

## Directory Structure (10 top-level folders)

| Directory | Contents |
| --- | --- |
| `app/` | Main loop, application state machine, key handling, action callbacks, power management |
| `board/` | Board initialization, pin definitions, power latch, and status LED |
| `config/` | Compile-time switches, default calibration and thresholds, Flash parameter structure and access |
| `display/` | Monochrome canvas, bitmap font, numeric formatting, three interface pages, and UI scheduling |
| `docs/` | Architecture, hardware wiring, serial protocol, and calibration procedure documentation |
| `drivers/` | Weighing ADC, SSD1306 OLED, and 4x4 matrix keypad drivers |
| `link/` | Binary frame protocol encoding/decoding, serial link, and host command dispatch |
| `measure/` | Median/adaptive filtering, creep model, zero tracking, history buffer, measurement engine |
| `platform/` | GPIO wrapper, 1ms timebase, software I2C, USART2, internal Flash writing |
| `tools/` | Host-side Python capture/monitor/calibration scripts, plus Makefile build fragments |

## Hardware Overview

- MCU: CH32V103C8T6
- Weighing ADC: HX711-compatible two-wire interface (SCLK PB8 / DOUT PB9)
- Display: SSD1306 128x64 OLED, software I2C (SCL PA5 / SDA PA7)
- Keypad: 4x4 matrix, rows PB14/PB13/PB12/PB11, columns PB15/PA8/PA9/PA10
- PC link: USART2 (TX PA2 / RX PA3, default 115200), can connect to a USB-to-serial module
- Power: power key PA0, power latch PA14/PB7, status LED PC13

For detailed wiring and precautions, see `docs/hardware.md`.

## Build and Flash

Prerequisites:

1. A RISC-V cross-compilation toolchain (for example the toolchain bundled with MounRiver, usually prefixed `riscv-none-embed-`; other toolchains can be used by overriding with `TOOL_PREFIX=riscv-none-elf-`).
2. The CH32V103 firmware library SDK, including the `Core/`, `Peripheral/`, `Startup/`, `Debug/` directories and linker script.
3. The flashing tool `wchisp` (optional, only needed for `make flash`).

Build commands:

```sh
make SDK_ROOT=/path/to/ch32v103_sdk TOOL_PREFIX=riscv-none-embed-
make SDK_ROOT=/path/to/ch32v103_sdk TOOL_PREFIX=riscv-none-embed- flash
```

Notes:

- By default the SDK is looked up at `../ch32v103_sdk`, but it can also be specified via `SDK_ROOT`.
- The build script automatically looks for `$(SDK_ROOT)/.ld`, `Link.ld`, `link.ld`, or `Core/Link.ld`; if the file name differs, specify it with `LDSCRIPT=/path/to/link.ld`.
- The Makefile automatically collects `Core/*.c`, `Peripheral/src/*.c`, `Startup/*.S`, `Debug/*.c`, as well as `system_ch32v10x.c` located in `Core/`, `Startup/`, or `User/`.
- Output artifacts are `build/gramcore.elf`, `build/gramcore.hex`, and `build/gramcore.bin`.

## Operating Instructions

| Key | Function |
| --- | --- |
| `CLR` | Zero/tare, takes the current weight as the new zero point |
| `MODE` | Switch page: weight -> waveform -> diagnostics |
| `OK` | Freeze/resume the displayed value (internal sampling continues) |
| `+/-` | Switch filter preset: FAST / NORM / SLOW, and write to Flash |
| `SET` | Enable/disable the PC data stream (the interface shows LINK:ON/OFF) |
| Numeric keys `0-9`, `.` | Reserved for a future calibration menu, currently inactive |

Top status indicators on the interface: `NET` normal weighing, `TARE` tared, `INIT` warming up, `STABLE` stable, `MOVE` changing, `HOLD` display frozen, `NOADC` sensor timeout.

## PC-Side Tools

The tools only depend on the Python standard library; the real-time serial mode requires `pyserial`.

```sh
# Real-time monitoring with optional CSV and ASCII waveform output
python3 tools/scale_monitor.py --port /dev/ttyUSB0 --baud 115200 --csv weight.csv --ascii

# Parse an existing binary capture
python3 tools/scale_monitor.py --file capture.bin

# Compute calibration coefficients with the two-point method and optionally write them to the device
python3 tools/calibrate.py --raw1 84210 --mass1 0 --raw2 253010 --mass2 100 --port /dev/ttyUSB0
```

For the protocol frame format, field offsets, and command definitions, see `docs/protocol.md`; for calibration steps, see `docs/calibration.md`.

## Current Limitations

- The weighing driver is implemented according to the HX711 two-wire timing and does not include CS1237-specific register configuration.
- The PC link uses the USART2 binary protocol and can connect to a PC via a USB-to-serial module; the chip's built-in USB device stack is not integrated.
- Calibration is done via the PC tool or by modifying `config/defaults.h`; the keypad numeric calibration menu is not yet implemented.
- Features such as temperature compensation, air buoyancy correction, piece counting, multiple units, and battery level display are not implemented.
- To use PA14 as the power latch pin, the SWD debug multiplexing is disabled after startup; debugging requires temporarily adjusting `board/board.c`.
