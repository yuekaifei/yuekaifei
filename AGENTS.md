# AGENTS.md

## Cursor Cloud specific instructions

### What this project is
Bare-metal embedded firmware for the **GD32F303CCT6A** (ARM Cortex-M4, 256 KB
Flash / 48 KB SRAM) — the "TPM 测油仪 / TPM Oil Meter" instrument. There is **no
host application, server, database, or network port**. "Running" the firmware
means flashing the built image onto the physical MCU over SWD; it cannot be
executed on the Linux VM (no matching QEMU machine — peripheral/RCU access would
just hang). The meaningful CI-style verification on this VM is a successful
cross-compile to a flashable image.

### Two build systems (both build the same sources)
- **Keil MDK-ARM** (`MDK-ARM/TPM_OilMeter.uvprojx`) — the original, Windows-only
  project. Cannot be built on Linux; documented in `README.md`.
- **GCC / make** (`Makefile` + `GCC/gd32f303cc_flash.ld`) — the Linux/CI build
  added for this environment. Uses the GNU startup file already shipped in the
  repo (`Firmware/CMSIS/GD/GD32F30x/Source/GNU/startup_gd32f303x_hd.c`).

### Build / lint / test commands (GCC build)
- Build: `make` → outputs `build/TPM_OilMeter.{elf,hex,bin}` and prints size.
- Section sizes only: `make size`
- Clean: `make clean`
- There is **no lint config and no automated test suite** in this repo. The only
  "test" is on-hardware manual verification (see `README.md` §5: 1 Hz LED on
  PB11, `TPM Oil Meter Ready` on UART1, key-press messages).

### Non-obvious gotchas
- The GCC build requires the `arm-none-eabi` toolchain (`gcc-arm-none-eabi`,
  `binutils-arm-none-eabi`). It is preinstalled in the Cloud VM snapshot; if
  `arm-none-eabi-gcc` is missing, `sudo apt-get install -y gcc-arm-none-eabi
  binutils-arm-none-eabi`.
- The linker script (`GCC/gd32f303cc_flash.ld`) is written specifically to match
  the symbols the GNU startup file consumes (`_vStackTop`,
  `__section_table_start`, `__data_section_table_end`, `__bss_section_table`,
  `__bss_section_table_end`). If you change either file, keep them in sync or the
  reset code that copies `.data` / zeroes `.bss` will break.
- Build uses hard-float (`-mfloat-abi=hard -mfpu=fpv4-sp-d16`) to match the
  Cortex-M4F. Any added libraries/objects must use the same float ABI.
- Linking pulls newlib stubs via `--specs=nosys.specs`; the
  `_close/_lseek/_read/_write is not implemented` linker *warnings* are expected
  and harmless (those syscalls are unused on bare metal).
- Build artifacts live in `build/` (git-ignored). The Keil project defines
  `USE_STDPERIPH_DRIVER` and `GD32F30X_HD`; the Makefile mirrors these.

### Important: the real code lives on a feature branch
On a fresh clone, `main` contains only a placeholder `README.md`. The actual
firmware (and this build setup) is on the `cursor/tpm-oilmeter-keil-a908` /
`cursor/setup-dev-env-*` branches. Make sure you are on a branch that contains
the `Firmware/`, `BSP/`, `User/`, `Application/` directories before building.
