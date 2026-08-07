// Arduino.h - host-build shim for native unit tests.
//
// src/timer_utils.h and src/sensors/base_sensor.h both #include <Arduino.h>.
// On the native platform there is no Arduino core, so this shim supplies just
// enough of it: a millis() backed by a clock the tests can drive directly.
// That keeps timing tests deterministic and instant - no sleeping.

#pragma once

#include <cmath>
#include <cstdint>
#include <cstring>

inline uint32_t& _test_millis_ref() {
    static uint32_t value = 0;
    return value;
}

inline uint32_t millis() { return _test_millis_ref(); }

namespace test_clock {
inline void set(uint32_t ms) { _test_millis_ref() = ms; }
inline void advance(uint32_t ms) { _test_millis_ref() += ms; }
inline void reset() { _test_millis_ref() = 0; }
} // namespace test_clock

using std::isinf;
using std::isnan;
