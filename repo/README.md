# Embedded Firmware Validation Harness (STM32F4)

A small, self-contained project demonstrating register-level bare-metal firmware
on an STM32F4 MCU, paired with a Python host-side test harness that validates
real hardware behaviour over a serial link — rather than relying on a vendor
HAL or mocked unit tests.

## Why this project exists

Most of my embedded work over the last 13 years has been firmware-side: bare-metal
and RTOS C across STM32, NXP, Microchip and AVR platforms, owning firmware on a
regulated medical device, and writing tests that validate firmware against real
hardware behaviour. This repo is a small, honest demonstration of that — built
from scratch, with no HAL abstraction hiding what the MCU is actually doing —
plus a Python test harness, which is a tool I wanted to build properly rather
than just claim familiarity with.

## What it does

- **Firmware** (`firmware/`): direct register-level drivers for USART2 and I2C1
  on an STM32F411, no CMSIS/HAL dependency, exposing a tiny binary command
  protocol over UART so a host machine can:
  - read/write GPIO state
  - issue I2C transactions (start/address/data/stop) to a connected I2C device
    and read back the result
  - run an internal UART loopback self-test on command

- **Host harness** (`host/`): a Python package (`pyserial`-based) that talks to
  the firmware over UART, and a small `pytest` suite that exercises the
  firmware against real hardware: UART loopback integrity, I2C ACK/NACK
  behaviour, and basic timing/retry handling on a flaky bus.

## Hardware target

Written for **STM32F411** (Nucleo-F411RE / similar F4 boards). Register
addresses are defined directly in `firmware/inc/stm32f411_regs.h` rather than
pulling in ST's CMSIS headers, so the mapping from C code to datasheet section
is explicit and auditable — useful for review, and honestly just how I prefer
to learn a new peripheral.

Adapting to another F4 part (F401/F407) mainly means checking clock tree and
peripheral base address differences in `stm32f411_regs.h`.

## Building the firmware

```
cd firmware
make            # produces build/firmware.elf and build/firmware.bin
make flash      # flashes via st-flash (stlink) — adjust for your programmer
```

Requires `arm-none-eabi-gcc` and (for flashing) `st-flash` from the stlink
tools. No HAL/CMSIS install needed — this project intentionally avoids them.

## Running the host tests

```
cd host
pip install -r requirements.txt
pytest tests/ --port /dev/ttyUSB0     # adjust serial port
```

The suite talks to the live board over UART and checks actual responses
against expected protocol behaviour — these are integration tests against
real hardware, not mocks.

## Project status

This is a learning/portfolio project, built to demonstrate register-level
firmware fundamentals and a proper host-side validation harness, not a
production driver library. Contributions/issues welcome if anyone finds it
useful as a reference.

## License

MIT — see `LICENSE`.
