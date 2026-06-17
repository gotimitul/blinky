# LED Blinker with CMSIS-RTOS2

This project implements a modular, multi-threaded LED control and logging system for STM32 microcontrollers, specifically targeting the STM32F4 Discovery board. It uses CMSIS-RTOS2 for real-time threading, RL-ARM FlashFS for file system logging, and USB CDC for host communication. The codebase is fully documented with Doxygen and is designed for extensibility and reliability.

---

## ✨ Features

- **Multi-threaded LED Control:** Each LED is managed by its own thread (`LedThread`), with thread-safe GPIO access using a counting semaphore.
- **Event-Driven Architecture:** Button events and inter-thread communication via event flags and semaphores.
- **Object-Oriented Design:** Modular classes for LED control, logging, and routing (`Led`, `LedThread`, `FsLog`, `UsbLogger`, `LogRouter`).
- **Static Memory Allocation:** All RTOS objects (threads, mutexes, semaphores, memory pools) use static allocation for reliability.
- **File System Logging:** Log messages to a file on the RL-ARM FlashFS RAM disk (`FsLog`), with replay and error recovery.
- **USB CDC Logging:** Real-time log output and command interface over USB (`UsbLogger`).
- **Log Replay:** Replay log file contents to USB on button press or command.
- **Logging Router:** Unified interface to route logs to file system, USB, or both (`LogRouter`).
- **Command Interface:** Change LED blink timing, set the system clock, and trigger log replay via USB commands.
- **Debug Support:** EventRecorder and printf-based debug output.
- **Boot Clock:** Timekeeping and timestamping support via `boot_clock.cpp`/`boot_clock.h`, with human-readable time and runtime clock setting.
- **Centralized Application Layer:** High-level application logic and initialization in `app.cpp`/`app.h`.
- **Virtual Logger Base:** Abstract logger interface (`logger.h`) for extensibility.
- **Extensible:** Easily add more LEDs, logging backends, or features.
- **Doxygen Documentation:** All code is documented for easy reference and maintainability.

---

## 📁 Project Structure

```
.
├── Application/              # Application source (C++)
│   ├── Inc/                  # Headers
│   └── Src/                  # Implementation
├── STM32CubeMX/              # CubeMX-generated platform code (HAL, USB, startup)
├── RTE/                      # Keil CMSIS runtime configuration
├── config/
│   └── linker/               # Linker scatter file
├── docs/
│   └── doxygen/              # Doxygen configuration
├── DebugConfig/              # Debugger settings
├── .vscode/                  # VS Code launch/tasks
├── .cursor/                  # Cursor agent configuration
├── blinky.csolution.yml      # CMSIS-Toolbox solution (source of truth)
├── blinky.cproject.yml       # CMSIS-Toolbox project
├── blinky.uvprojx            # Keil µVision project
└── out/                      # Build output (not committed)
```

Tracked source lives under `Application/`, `STM32CubeMX/`, and `RTE/`. CMSIS solution/project files stay at the repo root. Build artifacts, generated CMSIS files, and IDE-local state are gitignored.

---

## 🚦 How It Works

- **LED Threads:** Each `LedThread` instance controls a specific LED, toggling it at a configurable interval. Threads synchronize GPIO access using a shared semaphore.
- **Button Events:** Pressing the blue user button sets an event flag, which can trigger log replay or other actions.
- **Logging:** Use `FsLog` for file system logging and `UsbLogger` for USB CDC logging. The `LogRouter` class allows unified logging to both backends.
- **Log Replay:** Press the button or send a USB command to replay the log file contents over USB.
- **USB Command Interface:** Send commands over USB CDC to change LED blink timing, set the system clock, or request log replay.
- **Thread Safety:** All logging and hardware access is protected by mutexes, semaphores, and memory pools.
- **Boot Clock:** Provides timestamps for log entries and event tracking. Supports runtime clock setting via USB.
- **Application Layer:** The `app.cpp`/`app.h` files coordinate initialization and high-level application flow.

---

## 🖥️ USB Command Interface

You can interact with the firmware over the USB CDC (virtual COM port) using the following commands:

| Command         | Description                                                      |
|-----------------|------------------------------------------------------------------|
| `set on time`   | Prompt to set LED ON time in milliseconds (valid range: 100–2000). |
| `<number>`      | Set LED ON time directly (e.g., `500` sets ON time to 500 ms).   |
| `fsLog out`     | Replay file system logs to USB.                                  |
| `fsLog on`      | Enable file system logging (disables USB logging).               |
| `fsLog off`     | Disable file system logging.                                     |
| `log on`        | Enable USB logging (disables file system logging).               |
| `log off`       | Disable USB logging.                                             |
| `set clock`     | Prompt to set clock time in `hh:mm:ss` format.                   |
| `hh:mm:ss`      | Set the system clock to the specified time.                      |
| `help`          | Show this help message.                                          |

- **Example:** Sending `500` sets the LED ON time to 500 ms.
- **Example:** Sending `12:34:56` sets the system clock to 12:34:56.
- **Note:** Invalid commands or out-of-range values will result in an error message over USB.

---

## 🛠️ Requirements

- **Hardware:** STM32F4 Discovery board (tested platform)
- **Debugger:** ST-Link or J-Link (for flashing and debugging)
- **Software:**
  - CMSIS-RTOS2 (RTX5 or FreeRTOS)
  - RL-ARM FlashFS (for file system logging)
  - USB CDC middleware (for USB logging)
  - Arm toolchain (`arm-none-eabi-gcc`)
  - VS Code with Cortex-Debug extension (optional)
  - Doxygen (for documentation generation)

---

## 🚀 Getting Started

1. **Clone this repository.**
2. **Open the project in VS Code.**
3. **Configure your debugger and build tasks** in `.vscode/launch.json` and `.vscode/tasks.json`.
4. **Build and flash the firmware** to your STM32F4 Discovery board.
5. **Connect via USB** to view logs or send commands (e.g., change LED timing, set clock, or trigger log replay).
6. **Press the blue user button** to replay logs from the file system to USB.

---

## 📝 Documentation

- All source and header files are documented using Doxygen-style comments.
- To generate HTML documentation, run `doxygen docs/doxygen/Doxyfile` in the project root (requires Doxygen installed).

---

