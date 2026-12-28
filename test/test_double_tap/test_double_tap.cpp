#include <display/util/DoubleTapDetector.h>
#include <initializer_list>
#include <unity.h>

void setUp() {}
void tearDown() {}

// One sample every 100 ms; returns how many double taps were seen.
static int run(std::initializer_list<float> weights) {
    DoubleTapDetector detector;
    int hits = 0;
    uint32_t now = 0;
    for (float w : weights)
        hits += detector.feed(w, now += 100);
    return hits;
}

void test_double_tap() { TEST_ASSERT_EQUAL(1, run({18, 18, 60, 18, 18, 45, 40, 18.4f, 18})); }
void test_single_tap() { TEST_ASSERT_EQUAL(0, run({18, 60, 18, 18, 18})); }
void test_slow_taps() {
    TEST_ASSERT_EQUAL(0, run({0, 40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 40, 0, 0}));
}
// Trace from the simulator's smoothed scale.
void test_smoothed_double_tap() {
    TEST_ASSERT_EQUAL(1, run({62.4f, 68.7f, 72.8f, 69.2f, 66.8f, 65.3f, 70.6f, 74.0f, 69.9f, 67.3f, 65.6f, 64.5f, 63.7f, 63.3f}));
}
void test_adding_beans() { TEST_ASSERT_EQUAL(0, run({0, 6, 6, 6, 6, 6, 6, 6, 6, 12, 12, 12, 12, 12, 12, 12, 18, 18})); }
void test_cup_put_down_and_lifted() {
    TEST_ASSERT_EQUAL(0, run({0, 60, 60, 60, 60, 60, 60, 60, 60, 0, 60, 60, 60, 60, 60, 60, 60, 0}));
}
void test_first_reading_is_not_a_tap() { TEST_ASSERT_EQUAL(0, run({60, 60, 100, 60})); }

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_double_tap);
    RUN_TEST(test_single_tap);
    RUN_TEST(test_slow_taps);
    RUN_TEST(test_smoothed_double_tap);
    RUN_TEST(test_adding_beans);
    RUN_TEST(test_cup_put_down_and_lifted);
    RUN_TEST(test_first_reading_is_not_a_tap);
    return UNITY_END();
}
