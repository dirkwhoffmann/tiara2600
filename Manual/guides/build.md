# Building the Core {#guide_build}

The emulator core is located in the `TICore` directory of the repository. It is a plain C++20 library with a CMake build. The macOS application uses the same sources through the Xcode project.

## Requirements

- A C++20 compiler: GCC, Clang, or Visual Studio (MSVC)
- CMake

If CMake finds zlib, the core is built with support for compressed files (gzip). Without zlib, the build still succeeds and the compressed formats are unavailable.

## Targets

`TICore/CMakeLists.txt` defines the following targets and pulls in the libraries they depend on:

| Target | Description |
|--------|-------------|
| `TICore` | The emulator core as a library. It links the utility library `utlib` and the retro vault library `rvlib`. |
| `TiaraHeadless` | A small command-line app performing smoke tests (see @ref guide_headless "Headless App"). |
| `TiaraSelfTest` | The self-test of the core. |
| `TiaraCompare` | Compares Tiara with a reference emulator. Built on request; the games are not included. |
| `TiaraAudioCompare` | Records the audio output, to verify changes to the audio code. Built on request. |

With no build type set, CMake builds the Release configuration.

## Building on Linux and macOS

Configure, build, and run the self tests from the root of the repository:

```
cmake -B build -S TICore
cmake --build build
ctest --test-dir build --verbose
```

To build a Debug version, pass `-DCMAKE_BUILD_TYPE=Debug` to the first command. To choose a compiler, pass `-DCMAKE_CXX_COMPILER=clang++` (or `g++`) and the matching `-DCMAKE_C_COMPILER`.

## Building on Windows

With Visual Studio, use the compiler detected by CMake and select the configuration when building:

```
cmake -B build -S TICore
cmake --build build --config Release
ctest --test-dir build --build-config Release --verbose
```

With MinGW (MSYS2), use the Ninja generator:

```
cmake -G Ninja -B build -S TICore -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

The headless app additionally links `ws2_32` on Windows. CMake takes care of that.

## Self tests

`ctest` runs four tests:

| Test | Command | What it does |
|------|---------|--------------|
| TiaraFootprint | `TiaraHeadless --verbose --footprint` | Reports the size of the core objects. |
| TiaraSmoke | `TiaraHeadless --verbose --smoke` | Runs a RetroShell script that exercises the emulator. |
| TiaraDiagnose | `TiaraHeadless --verbose --diagnose` | Launches the emulator thread and runs the self-diagnosis script. |
| TiaraSelfTest | `TiaraSelfTest` | Checks the components of the core one by one. |

## Regression tests

RetroShell can run a test cartridge under fixed conditions and save a picture of the result, which a test script compares with a reference image:

```
regression setup NTSC
regression run test.bin
wait 2
regression save result.raw
```

`regression setup` reverts to the factory settings and selects the console (`NTSC`, `PAL`, or `SECAM`). `regression save` writes the visible part of the frame as raw RGB data and quits. `regression set WATCHDOG <cycles>` quits with an error if a test runs for too long.

## Using the core in your project

The easiest way to use the core is to add it as a subdirectory of your own CMake project:

```
add_subdirectory(path/to/TICore)
add_executable(myapp main.cpp)
target_link_libraries(myapp TICore)
```

Linking `TICore` brings in the other libraries and adds the `TICore` directory to the include path, so the API header is found with:

```cpp
#include "Tiara.h"
```

The class [tiara::Tiara](@ref tiara::Tiara) is the entry point of the API. The following program creates an emulator instance, attaches a cartridge, and runs it. The emulator computes frames in a thread of its own, so the main thread is free to do other work.

```cpp
#include "Tiara.h"

using namespace tiara;

// Receives all messages sent by the emulator. Note that the function is
// called on the emulator thread.
static void process(const void *listener, Message msg, std::exception_ptr error)
{
    // Forward the message to the user thread (not shown)
}

int main()
{
    // Create an emulator instance
    Tiara tiara;

    // Launch the emulator thread
    tiara.launch(nullptr, process);

    // Attach a cartridge. The console needs no ROMs
    tiara.attachCartridge("game.a26");

    // Configure the emulator
    tiara.set(Opt::ATARI_SPEED_BOOST, 100);

    // Start the emulator
    tiara.run();

    // Interact with the emulator, e.g., by pushing the joystick
    tiara.joystickAsync(1, GamePadAction::PRESS_FIRE);

    // ...
}
```

The chapter @ref guide_headless "Headless App" shows a complete program that is used for smoke tests.
