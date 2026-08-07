// Native Unity tests for BaseSensor::validate() - the guard that stops bad
// sensor reads reaching MQTT / Home Assistant.
// Run with:  pio test -e native

#include <unity.h>

#include <cstring>
#include <limits>

#include "sensors/base_sensor.h"

namespace {

// Minimal concrete sensor so the protected validate() can be exercised.
class StubSensor : public BaseSensor {
public:
    StubSensor(float lo, float hi) : _lo(lo), _hi(hi) {}

    const char* name() const override { return "stub"; }
    bool begin() override { return true; }
    SensorReading read() override { return validate(0.0f, "stub", "u"); }
    float range_min() const override { return _lo; }
    float range_max() const override { return _hi; }

    SensorReading check(float raw) { return validate(raw, "stub", "u"); }

private:
    float _lo;
    float _hi;
};

constexpr float kNaN = std::numeric_limits<float>::quiet_NaN();
constexpr float kInf = std::numeric_limits<float>::infinity();

} // namespace

void setUp() { test_clock::reset(); }
void tearDown() {}

void test_in_range_reading_is_valid() {
    StubSensor s(0.0f, 100.0f);
    TEST_ASSERT_TRUE(s.check(50.0f).valid);
}

void test_range_bounds_are_inclusive() {
    StubSensor s(0.0f, 100.0f);
    TEST_ASSERT_TRUE(s.check(0.0f).valid);
    TEST_ASSERT_TRUE(s.check(100.0f).valid);
}

void test_out_of_range_reading_is_rejected() {
    StubSensor s(0.0f, 100.0f);
    TEST_ASSERT_FALSE(s.check(-0.1f).valid);
    TEST_ASSERT_FALSE(s.check(100.1f).valid);
}

void test_nan_is_rejected() {
    StubSensor s(0.0f, 100.0f);
    TEST_ASSERT_FALSE(s.check(kNaN).valid);
}

void test_infinities_are_rejected() {
    StubSensor s(0.0f, 100.0f);
    TEST_ASSERT_FALSE(s.check(kInf).valid);
    TEST_ASSERT_FALSE(s.check(-kInf).valid);
}

void test_reading_carries_clock_timestamp() {
    StubSensor s(0.0f, 100.0f);
    test_clock::set(4242);
    TEST_ASSERT_EQUAL_UINT32(4242u, s.check(1.0f).timestamp);
}

void test_reading_propagates_name_and_unit() {
    StubSensor s(0.0f, 100.0f);
    SensorReading r = s.check(1.0f);
    TEST_ASSERT_EQUAL_STRING("stub", r.name);
    TEST_ASSERT_EQUAL_STRING("u", r.unit);
}

void test_negative_ranges_are_supported() {
    // DHT22 spec range: -40..80 C.
    StubSensor s(-40.0f, 80.0f);
    TEST_ASSERT_TRUE(s.check(-40.0f).valid);
    TEST_ASSERT_TRUE(s.check(-12.5f).valid);
    TEST_ASSERT_FALSE(s.check(-40.5f).valid);
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_in_range_reading_is_valid);
    RUN_TEST(test_range_bounds_are_inclusive);
    RUN_TEST(test_out_of_range_reading_is_rejected);
    RUN_TEST(test_nan_is_rejected);
    RUN_TEST(test_infinities_are_rejected);
    RUN_TEST(test_reading_carries_clock_timestamp);
    RUN_TEST(test_reading_propagates_name_and_unit);
    RUN_TEST(test_negative_ranges_are_supported);
    return UNITY_END();
}
