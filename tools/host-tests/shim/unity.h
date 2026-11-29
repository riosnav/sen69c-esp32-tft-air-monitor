// SPDX-License-Identifier: GPL-3.0-or-later

/// @file
/// @brief Minimal Unity stand-in for running test/test_core/test_main.cpp on a PC.
///
/// Implements the subset of the Unity C test framework used by the firmware's
/// unit tests, with zero external dependencies. Failed assertions unwind the
/// active test cleanly via an internal exception so RAII objects are destroyed
/// and tearDown() still runs before moving on to the next test.

#pragma once

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <type_traits>

/// Called by RUN_TEST() before each test function.
void setUp();
/// Called by RUN_TEST() after each test function.
void tearDown();

namespace unity_shim {

/// Internal exception thrown to abort only the currently running test.
struct TestFailure {};

/// Mutable state of the running test suite.
struct RunnerState {
  int tests = 0;               ///< Total tests executed.
  int failures = 0;            ///< Number of tests that failed.
  const char* currentTest = "";  ///< Name of the active test function.
};

/// Returns the singleton runner state.
inline RunnerState& state() {
  static RunnerState s;
  return s;
}

/// Resets suite counters before running tests.
inline void begin() { state() = RunnerState{}; }

/// Prints the summary line and returns the failure count.
inline int end() {
  const RunnerState& s = state();
  std::printf("\n-----------------------\n%d Tests %d Failures 0 Ignored\n%s\n", s.tests, s.failures,
              s.failures == 0 ? "OK" : "FAIL");
  return s.failures;
}

/// Runs one test function with setUp()/tearDown(), catching assertion failures.
inline void runTest(void (*fn)(), const char* name, const char* file, int line) {
  RunnerState& s = state();
  s.tests++;
  s.currentTest = name;
  bool passed = true;
  setUp();
  try {
    fn();
  } catch (const TestFailure&) {
    passed = false;
    s.failures++;
  }
  tearDown();
  if (passed) std::printf("%s:%d:%s:PASS\n", file, line, name);
}

/// Reports a failure and aborts the current test.
[[noreturn]] inline void fail(const char* file, int line, const char* detail,
                              const char* message = nullptr) {
  if (message && message[0] != '\0') {
    std::printf("%s:%d:%s:FAIL: %s (%s)\n", file, line, state().currentTest, detail, message);
  } else {
    std::printf("%s:%d:%s:FAIL: %s\n", file, line, state().currentTest, detail);
  }
  throw TestFailure{};
}

/// Converts an enum or integer to long long for diagnostic printing.
template <typename T>
inline long long toDiagInt(T value) {
  if constexpr (std::is_enum_v<T>) {
    return static_cast<long long>(static_cast<std::underlying_type_t<T>>(value));
  } else {
    return static_cast<long long>(value);
  }
}

/// Compares two values (enums or integers) without signed/unsigned warnings.
template <typename A, typename B>
inline bool equalValues(A a, B b) {
  if constexpr (std::is_same_v<A, B>) {
    return a == b;
  } else if constexpr (std::is_integral_v<A> && std::is_integral_v<B>) {
    if constexpr (std::is_signed_v<A> == std::is_signed_v<B>) {
      return a == b;
    } else if constexpr (std::is_signed_v<A>) {
      return a >= 0 && static_cast<std::make_unsigned_t<A>>(a) == b;
    } else {
      return b >= 0 && a == static_cast<std::make_unsigned_t<B>>(b);
    }
  } else {
    return a == b;
  }
}

/// Asserts that two integral or enum values are equal.
template <typename A, typename B>
inline void assertEqual(A expected, B actual, const char* file, int line,
                        const char* message = nullptr) {
  if (!equalValues(expected, actual)) {
    char buf[128];
    std::snprintf(buf, sizeof(buf), "Expected %lld Was %lld", toDiagInt(expected),
                  toDiagInt(actual));
    fail(file, line, buf, message);
  }
}

/// Asserts that two 32-bit values match, formatting failures in hex.
inline void assertEqualHex32(uint32_t expected, uint32_t actual, const char* file, int line,
                             const char* message = nullptr) {
  if (expected != actual) {
    char buf[128];
    std::snprintf(buf, sizeof(buf), "Expected 0x%08X Was 0x%08X", static_cast<unsigned>(expected),
                  static_cast<unsigned>(actual));
    fail(file, line, buf, message);
  }
}

/// Asserts that two floats match within Unity's default relative tolerance.
inline void assertEqualFloat(float expected, float actual, const char* file, int line,
                             const char* message = nullptr) {
  const float tol = 1e-5f * std::fmax(1.0f, std::fabs(expected));
  if (std::isnan(expected) || std::isnan(actual) || std::fabs(expected - actual) > tol) {
    char buf[128];
    std::snprintf(buf, sizeof(buf), "Expected %.6g Was %.6g", static_cast<double>(expected),
                  static_cast<double>(actual));
    fail(file, line, buf, message);
  }
}

/// Asserts that actual lies within +/-delta of expected.
inline void assertFloatWithin(float delta, float expected, float actual, const char* file, int line,
                              const char* message = nullptr) {
  if (std::isnan(delta) || std::isnan(expected) || std::isnan(actual) ||
      std::fabs(actual - expected) > std::fabs(delta)) {
    char buf[128];
    std::snprintf(buf, sizeof(buf), "Expected %.6g +/- %.6g Was %.6g",
                  static_cast<double>(expected), static_cast<double>(std::fabs(delta)),
                  static_cast<double>(actual));
    fail(file, line, buf, message);
  }
}

/// Asserts that two NUL-terminated strings are identical.
inline void assertEqualString(const char* expected, const char* actual, const char* file, int line,
                              const char* message = nullptr) {
  if (expected == nullptr && actual == nullptr) return;
  if (expected == nullptr || actual == nullptr || std::strcmp(expected, actual) != 0) {
    char buf[256];
    std::snprintf(buf, sizeof(buf), "Expected \"%s\" Was \"%s\"", expected ? expected : "(null)",
                  actual ? actual : "(null)");
    fail(file, line, buf, message);
  }
}

/// Asserts that a boolean condition is true.
inline void assertBool(bool expected, bool actual, const char* file, int line,
                       const char* message = nullptr) {
  if (expected != actual) {
    fail(file, line, expected ? "Expected TRUE Was FALSE" : "Expected FALSE Was TRUE", message);
  }
}

/// Asserts that a pointer is null or non-null.
inline void assertNull(bool expectNull, const void* ptr, const char* file, int line,
                       const char* message = nullptr) {
  const bool isNull = (ptr == nullptr);
  if (expectNull != isNull) {
    fail(file, line, expectNull ? "Expected NULL" : "Expected Non-NULL", message);
  }
}

}  // namespace unity_shim

#define UNITY_BEGIN() ::unity_shim::begin()
#define UNITY_END() ::unity_shim::end()
#define RUN_TEST(fn) ::unity_shim::runTest((fn), #fn, __FILE__, __LINE__)

#define TEST_ASSERT_EQUAL(expected, actual) \
  ::unity_shim::assertEqual((expected), (actual), __FILE__, __LINE__)
#define TEST_ASSERT_EQUAL_MESSAGE(expected, actual, msg) \
  ::unity_shim::assertEqual((expected), (actual), __FILE__, __LINE__, (msg))
#define TEST_ASSERT_EQUAL_HEX32(expected, actual)                                   \
  ::unity_shim::assertEqualHex32(static_cast<uint32_t>(expected),                   \
                                 static_cast<uint32_t>(actual), __FILE__, __LINE__)
#define TEST_ASSERT_EQUAL_FLOAT(expected, actual)                              \
  ::unity_shim::assertEqualFloat(static_cast<float>(expected),                 \
                                 static_cast<float>(actual), __FILE__, __LINE__)
#define TEST_ASSERT_FLOAT_WITHIN(delta, expected, actual)                                          \
  ::unity_shim::assertFloatWithin(static_cast<float>(delta), static_cast<float>(expected),         \
                                  static_cast<float>(actual), __FILE__, __LINE__)
#define TEST_ASSERT_EQUAL_STRING(expected, actual) \
  ::unity_shim::assertEqualString((expected), (actual), __FILE__, __LINE__)
#define TEST_ASSERT_TRUE(cond) \
  ::unity_shim::assertBool(true, static_cast<bool>(cond), __FILE__, __LINE__)
#define TEST_ASSERT_TRUE_MESSAGE(cond, msg) \
  ::unity_shim::assertBool(true, static_cast<bool>(cond), __FILE__, __LINE__, (msg))
#define TEST_ASSERT_FALSE(cond) \
  ::unity_shim::assertBool(false, static_cast<bool>(cond), __FILE__, __LINE__)
#define TEST_ASSERT_FALSE_MESSAGE(cond, msg) \
  ::unity_shim::assertBool(false, static_cast<bool>(cond), __FILE__, __LINE__, (msg))
#define TEST_ASSERT_NULL(ptr) ::unity_shim::assertNull(true, (ptr), __FILE__, __LINE__)
#define TEST_ASSERT_NOT_NULL(ptr) ::unity_shim::assertNull(false, (ptr), __FILE__, __LINE__)
#define TEST_FAIL() ::unity_shim::fail(__FILE__, __LINE__, "Fail")
#define TEST_FAIL_MESSAGE(msg) ::unity_shim::fail(__FILE__, __LINE__, "Fail", (msg))
