# Project Instructions

This repository is an STM32F407VGTx firmware project: a multi-threaded LED blinker with USB and file-system logging, built with CMSIS-RTOS2 (FreeRTOS), CMSIS-Toolbox, and Arm Compiler 6.

## Code Style

- Use C++ for application logic under `Application/`; keep CubeMX-generated C code unchanged unless required.
- Document public APIs with Doxygen-style comments (`@file`, `@brief`, `@param`, `@defgroup`).
- Prefer static RTOS allocation (static stacks, control blocks, memory pools) over dynamic allocation.
- Use existing patterns: singletons via `getInstance()`, virtual base classes (e.g. `Logger`), and `LogRouter` for unified logging.
- Use `std::int8_t` for status codes and `std::atomic_*` for shared mutable state across threads.
- Match existing naming: PascalCase classes, snake_case RTOS callbacks, `constexpr` for compile-time constants.

## Architecture

- `Application/Src/app.cpp` — entry point; creates LED threads and a supervisor thread.
- `LedThread` — one RTOS thread per LED; shared on-time and GPIO semaphore.
- `LogRouter` — routes logs to `UsbLogger` and/or `FsLog`.
- `BootClock` — timestamps and runtime clock setting via USB commands.
- Build metadata lives in `blinky.csolution.yml`, `blinky.cproject.yml`, and `STM32CubeMX/`.
- Linker script: `config/linker/blinky_Target_1.sct`.
- Doxygen config: `docs/doxygen/Doxyfile`.

## Build and Test

Local development uses CMSIS-Toolbox and the Arm Compiler (AC6):

```bash
csolution convert blinky.csolution.yml
cbuild blinky.csolution.yml --context blinky+Target_1
```

Generated CMSIS build files (`*.cbuild*.yml`, `out/`) are not committed; regenerate them locally after checkout.

Flash and debug use pyOCD with ST-Link (see `.vscode/tasks.json` and `.vscode/launch.json`).

Compile-time flags include `RUN_TIME`, `FS_LOG`, and `DEBUG`. After building, check `out/blinky/Target_1/compile_commands.json` for the active configuration.

Generate documentation from the repo root:

```bash
doxygen docs/doxygen/Doxyfile
```

## Constraints

- Target hardware: STM32F4 Discovery (STM32F407VGTx).
- Thread-safe GPIO access uses a counting semaphore shared across `LedThread` instances.
- USB commands are handled in `UsbLogger`; see README.md for the command reference.
- Do not add heap-heavy or unbounded dynamic allocation in RTOS paths.

## Cursor Cloud Specific Instructions

- The cloud VM may not have CMSIS-Toolbox, Arm Compiler, or ST-Link hardware. Focus on source changes, static analysis, and documentation unless the toolchain is installed.
- Application source to edit: `Application/Inc/` and `Application/Src/`.
- Avoid editing generated CubeMX output unless the change is intentional and documented.
- When adding features, follow the modular class pattern used by existing loggers and LED components.
