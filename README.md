# stm32-template

A small bare-metal STM32 base project: no HAL, no CubeMX. It uses the official CMSIS device headers, its own startup code, linker scripts and drivers, and a `boards/` layer so the same application code builds for different chips.

| Board | MCU | Status |
|---|---|---|
| `nucleo_f401re` | STM32F401RE | Tested on hardware |
| `macropad_g431` | STM32G431CB | Builds; not yet tested on hardware |

## Features

- CMSIS device headers as git submodules (correct register names for every part)
- Per-family drivers behind one public API: GPIO, EXTI (interrupt-on-pin with callbacks), USART, SysTick (1 ms tick, `delay_ms`)
- Complete vector table with a safe default handler in every unused slot
- Weak `console_write()` hook, so `printf` goes wherever the board sends it (UART on the Nucleo, discarded on boards without a console)
- Build system with dependency tracking, `--gc-sections` and a linker map
- `compile_commands.json` generation for clangd / VS Code

## Prerequisites

- `arm-none-eabi-gcc` (GNU Arm Embedded toolchain)
- `openocd` and an ST-Link (the Nucleo has one onboard)
- `make`
- `bear` (optional, for editor support)

macOS: `brew install --cask gcc-arm-embedded openocd` and `brew install bear`.

## Getting started

Using this repo as a template? Create your project with "Use this template" on GitHub. GitHub does not copy submodules, so initialise them after cloning:

```sh
git clone https://github.com/<you>/<your-project>
cd <your-project>
git submodule add https://github.com/STMicroelectronics/cmsis_device_f4 vendor/cmsis_device_f4
git submodule add https://github.com/STMicroelectronics/cmsis_device_g4 vendor/cmsis_device_g4
git submodule add https://github.com/ARM-software/CMSIS_6 vendor/cmsis_core
```

Cloning the template directly works with:

```sh
git clone --recursive https://github.com/Gappylul/stm32-template
```

Check that `vendor/cmsis_core/CMSIS/Core/Include` exists. If you use a different CMSIS core repo, adjust `INCS` in the Makefile.

## Build and flash

```sh
make BOARD=nucleo_f401re            # build
make BOARD=nucleo_f401re flash      # build + program via OpenOCD, verify, reset
make BOARD=macropad_g431
make clean
```

`BOARD` defaults to `nucleo_f401re`. Output goes to `build/<board>/fw.elf`; the `.elf` carries its own load addresses, so OpenOCD needs nothing else.

### Editor support

```sh
make compiledb-all     # one compile_commands.json covering every board
```

Restart clangd afterwards. Use `make compiledb BOARD=<board>` for a single board.

### Debugging

```sh
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg     # terminal 1
arm-none-eabi-gdb build/nucleo_f401re/fw.elf               # terminal 2
(gdb) target extended-remote :3333
(gdb) monitor reset halt
(gdb) load
```

## Layout

```
boards/<board>/     board.h (pins, clocks), board.c (board_init, console hook),
                    board.mk (family, flags, OpenOCD config), memory.ld
core/<family>/      startup.c: reset handler and vector table
core/syscalls.c     newlib stubs; printf goes through console_write()
drivers/<family>/   gpio, exti, usart for that chip family
drivers/systick.c   shared (Cortex-M core peripheral)
include/            public headers, identical for every family
linker/common.ld    shared sections; memory.ld is included from the board
src/main.c          application
vendor/             CMSIS submodules
```

Application code includes only `include/` headers and `board.h`, so it never names a chip family.

## Adding a board

1. Copy an existing folder in `boards/` and rename it.
2. Edit `board.mk`: `FAMILY` (`f4`, `g4`, ...), the `-D` chip define, and the OpenOCD target file.
3. Edit `memory.ld` with the chip's flash and RAM sizes (check the datasheet).
4. Edit `board.h` for pins and clock frequencies, and `board.c` for `board_init()`.
5. If the family is new, add `core/<family>/startup.c` and `drivers/<family>/{gpio,exti,usart}.c`, plus a matching CMSIS device submodule and a case in `INCS`.
6. `make BOARD=<new-board>`

Boards without a user button simply don't define `BOARD_BTN_PORT`; `main.c` skips the button code.

## Known limitations

- Clocks stay on the internal oscillator after reset (16 MHz HSI). There is no PLL setup yet.
- The G4 drivers have not been run on real hardware yet.
- `macropad_g431` has no console UART wired, so `printf` output is discarded there.
- On the macropad, PA11/PA12 (USB), PA13/PA14 (SWD) and PB8 (BOOT0) are reserved.

## License

MIT, see [LICENSE.md](LICENSE.md).