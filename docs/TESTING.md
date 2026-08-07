# Testing

Logic that doesn't touch hardware is tested on the host with
[Unity](https://docs.platformio.org/en/latest/advanced/unit-testing/frameworks/unity.html),
so the suite runs in milliseconds and needs no board attached.

```bash
pio test -e native
```

## How it works

`src/timer_utils.h` and `src/sensors/base_sensor.h` both `#include <Arduino.h>`,
which doesn't exist on the native platform. `test/native_shims/Arduino.h` supplies
just enough of it — principally a `millis()` backed by a clock the tests drive
directly:

```cpp
test_clock::set(0xFFFFFFFFu - 500);
test_clock::advance(1000);
```

That makes timing behaviour deterministic and instant. No `sleep()`, no flaky
tests, and edge cases like the `millis()` rollover at `UINT32_MAX` — which would
otherwise take 49 days to reach — are reachable in a single line.

`test_build_src = no` keeps Arduino-only sources (`main.cpp`, `wifi_manager.cpp`,
`mqtt_client.cpp`, …) out of the native build; only the headers under test are
compiled.

## Coverage

**`test_native_timer`** — the non-blocking scheduler primitive every sensor
read, MQTT publish and OLED page-flip depends on:

- first `ready()` primes the timer without firing
- no fire before the interval elapses; fires exactly at it
- fires once per period, not repeatedly
- `trigger()` forces the next `ready()`
- `reset()` defers without firing
- `set_interval()` applies immediately
- correct behaviour across the `millis()` rollover

**`test_native_validation`** — `BaseSensor::validate()`, the guard that stops a
bad read reaching Home Assistant:

- in-range readings accepted, range bounds inclusive
- out-of-range readings rejected
- `NaN` rejected (what a disconnected DHT returns)
- `+inf` / `-inf` rejected
- timestamp stamped from the clock; name and unit propagated
- negative ranges work (DHT22 is specified down to -40 °C)

## CI

[`.github/workflows/platformio.yml`](../.github/workflows/platformio.yml) builds
the firmware and runs the native suite on every push and pull request. The build
step generates the gitignored `include/config.h` from `config.h.example`, so CI
compiles without any real credentials.
