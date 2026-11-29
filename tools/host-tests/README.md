# Host unit tests

Builds and runs the firmware's unit tests (`test/test_core/test_main.cpp`) on a
PC, without an ESP32-S3 board or an internet connection.

It compiles the same hardware-independent libraries (`lib/aqcore`,
`lib/netcore`, `lib/powercore`) and test suite that `pio test` runs on the
board, using a minimal stand-in for Unity (`shim/unity.h`).

## Running

**Windows**: requires Visual Studio 2022 or later with the **Desktop
development with C++** workload (MSVC, CMake and Ninja). In PowerShell, from
the repository root:

```powershell
tools\host-tests\run.ps1
```

It builds into `%LOCALAPPDATA%\sen69c-air-monitor\host-tests` (outside the
project folder) and runs all tests.

**Linux** (and macOS): requires a C++17 compiler (GCC or Clang), CMake 3.20 or
later and, optionally, Ninja:

```sh
tools/host-tests/run.sh
```

It builds into `~/.cache/sen69c-air-monitor/host-tests` (or the directory
passed as an argument) and runs all tests. You can also run the suite via
CTest (`ctest --test-dir <build dir> --output-on-failure`).
