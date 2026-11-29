#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Builds and runs the firmware's unit tests on a PC with GCC or Clang, CMake,
# and Ninja if installed (else make).
#   ./run.sh [BUILD_DIR]
# BUILD_DIR is by default $XDG_CACHE_HOME/sen69c-air-monitor/host-tests
# (~/.cache/... without XDG_CACHE_HOME), outside the project.
set -e

here=$(cd "$(dirname "$0")" && pwd)
build=${1:-"${XDG_CACHE_HOME:-$HOME/.cache}/sen69c-air-monitor/host-tests"}

if [ ! -f "$build/CMakeCache.txt" ] && command -v ninja >/dev/null 2>&1; then
  cmake -S "$here" -B "$build" -G Ninja -DCMAKE_BUILD_TYPE=Release
else
  cmake -S "$here" -B "$build" -DCMAKE_BUILD_TYPE=Release
fi
cmake --build "$build" --parallel
exec "$build/host-tests"
