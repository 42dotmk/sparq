# How sparq is built

This page explains how sparq is organized and why. You do not need to know any embedded framework to follow it.
If you want to blink an LED first, read [Getting started](GettingStarted.md) and come back later.

## The big picture

A program that uses sparq, such as the drone [storm-wing](https://github.com/42dotmk/storm-wing), sits on top.
It decides *what* the hardware should do. sparq sits below it and knows *how* to do it on each chip.

```text
 your program   for example storm-wing: flight control, safety, which pin is which
     │ uses
 ┌───▼────────────────────────────── sparq ─────────────────────────────────┐
 │ Drivers                          sensors, radios, motors (portable)       │
 │     │ uses                                                                │
 │ HardwareAbstractionLayer         interfaces, such as IMotor               │
 │     ▲ implemented by                                                      │
 │ PlatformAbstractionLayer         hardware code: EspIdf, Zephyr, Host (PC) │
 │                                                                           │
 │ OperatingSystemAbstractionLayer  threads, timers, logging                 │
 │ Common                           Result, ErrorCode, Vector3               │
 └───────────────────────────────────────────────────────────────────────────┘
```

Read the picture from the middle:

- **HardwareAbstractionLayer** describes what a piece of hardware can do, without saying which chip it is on.
  `IDigitalOutputPin` says "this pin can be switched on and off". Nothing more.
- **PlatformAbstractionLayer** contains one real implementation of each interface for each platform. The
  ESP-IDF `DigitalOutputPin` calls Espressif's functions, the Zephyr one calls Zephyr's functions, and the
  `Host` one only remembers its state, so that tests can run on a PC.
- **Drivers** build on the interfaces. A motion sensor driver needs "a chip with registers", not "I2C on an
  ESP32", so the same driver works on every chip and can be tested on a PC.
- **OperatingSystemAbstractionLayer** gives threads, timers, a mutex and logging. Each operating system
  (FreeRTOS in ESP-IDF, Zephyr, and the PC) has its own backend.
- **Common** holds small types that everything uses, such as `Result` and `ErrorCode`.

## Seven design rules

1. **sparq is one library.** CMake knows it as `sparq::sparq`, ESP-IDF as one component and Zephyr as one
   module. All three read the same list of source files, `cmake/SparqSources.cmake`, so a new file is added in
   one place only.
2. **Every file has one obvious home.** Interfaces go in `HardwareAbstractionLayer`, code that includes an SDK
   header goes in `PlatformAbstractionLayer` (or in `OperatingSystemAbstractionLayer/Backend` for threads and
   logging), and everything else goes in `Drivers`.
3. **The board initializes, everyone else just uses.** Only the concrete hardware classes have
   `initialize()`, and only the code that sets up the board calls it. Interfaces have no `initialize()`, so
   whoever receives an interface can use it straight away.
4. **What cannot fail returns nothing.** Once a pin is initialized, switching it always works, so
   `setLogicalState` returns `void`. Talking to another chip can always fail, so those functions return
   `Result`.
5. **Firmware uses no heap, no exceptions and no RTTI.** Objects that live as long as the program are
   `static`. Interfaces have a protected destructor, because a public virtual destructor would pull `malloc`
   and `free` into the firmware.
6. **Logic knows nothing about hardware or threads.** A flight controller turns inputs into outputs, and that
   is all. That is why it can be tested on a PC.
7. **No `#if` to choose a platform.** The build system picks the right folder instead.

## Errors

A function that can fail returns `sparq::Result<Value>`. It is the standard `std::expected<Value, ErrorCode>`
under a shorter name: it holds either the value or the reason for the failure.

```cpp
sparq::Result<int> const voltage = this->pin.readVoltageInMillivolts();
if (!voltage)
{
    return std::unexpected{ voltage.error() };   // pass the reason on
}
useVoltage(*voltage);
```

## Threads and logging

Use sparq's `Thread`, `PeriodicTimer`, `MonotonicClock`, `sleepFor`, `Mutex` and `LatestValue` instead of
`std::thread` and `std::mutex`, which Zephyr does not support. Pass data between threads with `LatestValue`.

Log with `SPARQ_LOG_ERROR`, `SPARQ_LOG_WARNING`, `SPARQ_LOG_INFO` and `SPARQ_LOG_DEBUG`, which take printf-style
text and use the logger that each SDK already has. Do not use `<iostream>`, `<format>` or `<print>` in
firmware: they need far more flash than a small chip has.

## Folders

```text
sparq/
├── Common/
├── HardwareAbstractionLayer/
├── OperatingSystemAbstractionLayer/
│   └── Backend/                           Host, FreeRtos and Zephyr
├── PlatformAbstractionLayer/              EspIdf, Zephyr and Host
├── Drivers/                               added when the first driver arrives
├── Examples/                              one small program per feature
├── Testing/                               Tests/ for the PC, OnChip/ for a chip
├── Documentation/
├── cmake/SparqSources.cmake               the list of source files
├── CMakeLists.txt, CMakePresets.json, vcpkg.json     for the PC and vcpkg
├── idf_component.yml                                 for ESP-IDF
└── zephyr/                                           for Zephyr
```

Every include still starts with `sparq/`, for example `#include <sparq/Common/Result.hpp>`, and the installed
headers live under `include/sparq/...`. The build system creates that `sparq/` include prefix in the build
directory, so the source tree itself does not need a second `sparq/` folder. That way a file called
`Common/Types.hpp` in another library can never be confused with sparq's.

## One library, three build systems

| Build system | Files in sparq | How a program adds sparq |
| --- | --- | --- |
| PC, through vcpkg | `CMakeLists.txt`, `vcpkg.json` | `"sparq"` in `vcpkg.json`, then `find_package(sparq CONFIG REQUIRED)` |
| ESP-IDF | `CMakeLists.txt` (first lines), `idf_component.yml` | a Git address and a version in `idf_component.yml` |
| Zephyr | the `zephyr/` folder | a project entry in `west.yml` |

[Getting started](GettingStarted.md) shows each of them step by step.

**Why not use vcpkg for firmware too?** A vcpkg package is compiled once, for one known compiler. Firmware
cannot work that way: the chip, the board and its settings decide how each file is compiled. vcpkg would also
need a package for every vendor's SDK, while Zephyr already supports all of them.
