# Getting started

This page takes you from a computer with nothing installed to a blinking LED. Pick one of the three paths:

| Path | You need | You get |
| --- | --- | --- |
| [A. The PC](#a-the-pc) | Only a computer | sparq's unit tests run, and you can use sparq in your own PC program |
| [B. ESP32 with ESP-IDF](#b-esp32-with-esp-idf) | An ESP32 DevKit board and a USB cable | The LED on pin 2 blinks |
| [C. Any chip with Zephyr](#c-any-chip-with-zephyr) | A board that Zephyr supports, for example a Nucleo-F411RE | The board's LED blinks |

The commands are written for PowerShell on Windows. On Linux and macOS they are the same, except that paths use
`/` and you activate Python environments with `source`.

If a word is new to you: *firmware* is the program that runs on the chip, *flashing* means copying it onto the
chip, and an *SDK* is the set of tools and libraries that a chip maker provides.

## Get sparq

All three paths start with a copy of sparq. Install [Git](https://git-scm.com/downloads), then:

```powershell
git clone https://github.com/42dotmk/sparq.git
cd sparq
```

## A. The PC

The PC cannot blink a real LED, but it is where you test code quickly. sparq's `Host` platform has pretend pins
that remember their state, so tests can check what the firmware would do.

1. Install a C++ compiler that supports C++23:
   - Windows: [Visual Studio 2022 or newer](https://visualstudio.microsoft.com/), with the workload
     "Desktop development with C++". It includes Ninja.
   - Linux: GCC 14 or newer, for example `sudo apt install g++-14`.
2. Install [CMake](https://cmake.org/download/) 3.25 or newer. On Linux, also install
   [Ninja](https://ninja-build.org/).
3. Install [vcpkg](https://learn.microsoft.com/vcpkg/get_started/get-started), and set the environment variable
   `VCPKG_ROOT` to its folder. vcpkg downloads GoogleTest for the tests.
4. Build and run the tests in the sparq folder. On Windows, use "Developer PowerShell for VS" from the Start menu,
   because Ninja finds the Visual Studio compiler only there:

   ```powershell
   cmake --preset dev
   cmake --build --preset dev
   ctest --preset dev
   ```

   The last line should say `100% tests passed`.

### Use sparq in your own PC program

Add base42's registry to your program's `vcpkg-configuration.json`:

```json
{
    "default-registry": {
        "kind": "git",
        "repository": "https://github.com/microsoft/vcpkg",
        "baseline": "<a commit of microsoft/vcpkg>"
    },
    "registries": [
        {
            "kind": "git",
            "repository": "https://github.com/42dotmk/base42-vcpkg-registry",
            "packages": [ "sparq" ],
            "baseline": "<a commit of base42-vcpkg-registry>"
        }
    ]
}
```

Add `"sparq"` to the `dependencies` in your `vcpkg.json`, and link it in your `CMakeLists.txt`:

```cmake
find_package(sparq CONFIG REQUIRED)
target_link_libraries(my-program PRIVATE sparq::sparq)
```

## B. ESP32 with ESP-IDF

1. Install ESP-IDF 5.5 with Espressif's
   [installation guide](https://docs.espressif.com/projects/esp-idf/en/v5.5.1/esp32/get-started/index.html).
   On Windows, the "ESP-IDF Tools Installer" does everything and adds an "ESP-IDF PowerShell" shortcut.
2. Open the ESP-IDF PowerShell (or run ESP-IDF's `export.ps1`), and go to the sparq folder.
3. Build the Blink example:

   ```powershell
   idf.py -C Examples/Blink/EspIdf set-target esp32 build
   ```

   It takes a few minutes the first time. It is finished when it prints `sparq-blink.bin binary size`.
4. Connect the board over USB. Find its port: on Windows it is a `COM` port in the Device Manager, on Linux
   usually `/dev/ttyUSB0`. Then flash the firmware and watch its messages:

   ```powershell
   idf.py -C Examples/Blink/EspIdf -p COM3 flash monitor
   ```

   The LED on pin 2 now blinks twice per second. Most DevKit boards have a blue LED there. Press `Ctrl+]` to
   leave the monitor.

### Use sparq in your own ESP-IDF program

In your program's `main/idf_component.yml`, add sparq with the version you want:

```yaml
dependencies:
  sparq:
    git: https://github.com/42dotmk/sparq.git
    version: v0.2.0
```

The next `idf.py build` downloads it. Look at `Examples/Blink/EspIdf/main/main.cpp` for how to create a pin and a
thread, and copy `Examples/Blink/EspIdf/sdkconfig.defaults` into your program: sparq's timers need its
1000 Hz setting.

## C. Any chip with Zephyr

1. Install Zephyr 4.5 and the Zephyr SDK with Zephyr's
   [getting started guide](https://docs.zephyrproject.org/latest/develop/getting_started/index.html). When it
   says `west init`, use `west init --mr v4.5.0 zephyrproject`. Do this in a new folder, not inside sparq.
2. In every new terminal, activate Zephyr's Python environment and go to the `zephyrproject` folder.
3. Build the Blink example. Put the path of your sparq folder in both places, and replace `nucleo_f411re` with
   your board's name from the [list of boards](https://docs.zephyrproject.org/latest/boards/index.html):

   ```powershell
   west build -p always -b nucleo_f411re -d build/blink C:/path/to/sparq/Examples/Blink/Zephyr -- '-DZEPHYR_EXTRA_MODULES=C:/path/to/sparq'
   ```

   Keep the single quotes around the last argument: without them, PowerShell splits it at the colon. The build
   is finished when it prints a `Memory region` table.
4. Connect the board over USB and flash it:

   ```powershell
   west flash -d build/blink
   ```

   The board's LED (Zephyr calls it `led0`) now blinks twice per second. Boards without such an LED need a small
   file in `Examples/Blink/Zephyr/boards/`. The ESP32 file there shows how.

### Use sparq in your own Zephyr program

Add sparq to your program's `west.yml`, next to Zephyr:

```yaml
manifest:
  remotes:
    - name: zephyrproject-rtos
      url-base: https://github.com/zephyrproject-rtos
    - name: 42dotmk
      url-base: https://github.com/42dotmk
  projects:
    - name: zephyr
      remote: zephyrproject-rtos
      revision: v4.5.0
      import: true
    - name: sparq
      remote: 42dotmk
      revision: v0.2.0
      path: modules/lib/sparq
```

Run `west update`, then add these lines to your program's `prj.conf`:

```text
CONFIG_CPP=y
CONFIG_STD_CPP23=y
CONFIG_SPARQ=y
```

## Next steps

- Read [How sparq is built](Architecture.md) to learn where code belongs.
- Read [Contributing](../CONTRIBUTING.md) before you change sparq.
