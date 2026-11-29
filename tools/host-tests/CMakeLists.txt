# SPDX-License-Identifier: GPL-3.0-or-later
#
# Desktop runner for the firmware's unit tests (test/test_core/test_main.cpp):
# builds the hardware-independent libraries in lib/ with a minimal Unity
# stand-in (shim/unity.h) so the suite runs on a PC without the ESP32-S3 board.
# Works with Visual Studio's compiler on Windows (run.ps1 sets it up) and with
# GCC or Clang on Linux (run.sh).

cmake_minimum_required(VERSION 3.20)
project(host_tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(FIRMWARE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../.." CACHE PATH "The firmware")
if(NOT EXISTS "${FIRMWARE_DIR}/test/test_core/test_main.cpp")
  message(FATAL_ERROR "No firmware tests in ${FIRMWARE_DIR}; set FIRMWARE_DIR.")
endif()

add_executable(host-tests
  "${FIRMWARE_DIR}/test/test_core/test_main.cpp"
  "${FIRMWARE_DIR}/lib/aqcore/src/AirQuality.cpp"
  "${FIRMWARE_DIR}/lib/aqcore/src/ButtonLogic.cpp"
  "${FIRMWARE_DIR}/lib/aqcore/src/Comfort.cpp"
  "${FIRMWARE_DIR}/lib/aqcore/src/History.cpp"
  "${FIRMWARE_DIR}/lib/netcore/src/Ipv4.cpp"
  "${FIRMWARE_DIR}/lib/netcore/src/LoginGuard.cpp"
  "${FIRMWARE_DIR}/lib/netcore/src/WifiChoice.cpp"
  "${FIRMWARE_DIR}/lib/powercore/src/BatteryWatch.cpp")

target_include_directories(host-tests PRIVATE
  shim
  "${FIRMWARE_DIR}/lib/aqcore/src"
  "${FIRMWARE_DIR}/lib/netcore/src"
  "${FIRMWARE_DIR}/lib/powercore/src")

if(MSVC)
  target_compile_options(host-tests PRIVATE /W4 /utf-8 /Zc:__cplusplus)
  target_compile_definitions(host-tests PRIVATE _CRT_SECURE_NO_WARNINGS)
else()
  target_compile_options(host-tests PRIVATE -Wall -Wextra)
endif()

include(CTest)
add_test(NAME core_tests COMMAND host-tests)
