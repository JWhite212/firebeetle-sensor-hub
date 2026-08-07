// Native Unity tests for the non-blocking Timer.
// Run with:  pio test -e native

#include <unity.h>

#include "timer_utils.h"

void setUp() { test_clock::reset(); }
void tearDown() {}

void test_first_call_primes_without_firing() {
    Timer t(1000);
    TEST_ASSERT_FALSE(t.ready());
}

void test_does_not_fire_before_interval() {
    Timer t(1000);
    t.ready();
    test_clock::advance(999);
    TEST_ASSERT_FALSE(t.ready());
}

void test_fires_exactly_at_interval() {
    Timer t(1000);
    t.ready();
    test_clock::advance(1000);
    TEST_ASSERT_TRUE(t.ready());
}

void test_fires_only_once_per_period() {
    Timer t(1000);
    t.ready();
    test_clock::advance(1000);
    TEST_ASSERT_TRUE(t.ready());
    TEST_ASSERT_FALSE(t.ready());
    test_clock::advance(1000);
    TEST_ASSERT_TRUE(t.ready());
}

void test_trigger_forces_next_ready() {
    Timer t(5000);
    t.ready();
    t.trigger();
    TEST_ASSERT_TRUE(t.ready());
}

void test_reset_defers_without_firing() {
    Timer t(1000);
    t.ready();
    test_clock::advance(900);
    t.reset();
    test_clock::advance(900);
    TEST_ASSERT_FALSE(t.ready());
    test_clock::advance(100);
    TEST_ASSERT_TRUE(t.ready());
}

void test_survives_millis_rollover() {
    // Unsigned subtraction must keep working as millis() wraps past UINT32_MAX.
    test_clock::set(0xFFFFFFFFu - 500);
    Timer t(1000);
    t.ready();
    test_clock::advance(999);
    TEST_ASSERT_FALSE(t.ready());
    test_clock::advance(1);
    TEST_ASSERT_TRUE(t.ready());
}

void test_set_interval_applies_immediately() {
    Timer t(10000);
    t.ready();
    t.set_interval(100);
    test_clock::advance(100);
    TEST_ASSERT_TRUE(t.ready());
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_first_call_primes_without_firing);
    RUN_TEST(test_does_not_fire_before_interval);
    RUN_TEST(test_fires_exactly_at_interval);
    RUN_TEST(test_fires_only_once_per_period);
    RUN_TEST(test_trigger_forces_next_ready);
    RUN_TEST(test_reset_defers_without_firing);
    RUN_TEST(test_survives_millis_rollover);
    RUN_TEST(test_set_interval_applies_immediately);
    return UNITY_END();
}
