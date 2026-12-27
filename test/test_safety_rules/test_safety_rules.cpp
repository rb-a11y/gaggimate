// Grind-by-weight time limit, loose temperature sensor detection and the web Origin check.
#include <display/util/GaugeTouch.h>
#include <unity.h>

static unsigned long fakeMillis = 0;
static unsigned long millis() { return fakeMillis; }
#define ESP_LOGI(...)
#define ESP_LOGW(...)

#include "display/core/process/GrindProcess.h"
#include "display/util/OriginCheck.h"
#include "peripherals/StallDetector.h"

void setUp() { fakeMillis = 1000; }
void tearDown() {}

void test_grind_stops_when_scale_goes_quiet() {
    GrindProcess grind(ProcessTarget::VOLUMETRIC, 0, 18.0, 0.0);
    fakeMillis += GRIND_SAFETY_DURATION_MS - 1;
    grind.progress();
    TEST_ASSERT_TRUE(grind.isActive());
    fakeMillis += 1;
    grind.progress();
    grind.progress(); // keeps running on a finished process
    TEST_ASSERT_FALSE(grind.isActive());
    TEST_ASSERT_EQUAL(-1, static_cast<int>(grind.getNewDelayTime()));
}

// Calls once a second for `seconds`, temperature changing by `rise` per call.
static bool run(StallDetector &d, int seconds, float temp, float rise, float setpoint, bool heaterOn) {
    bool stalled = false;
    for (int i = 0; i < seconds; i++) {
        fakeMillis += 1000;
        stalled |= d.stalled(temp + rise * i, setpoint, heaterOn, millis());
    }
    return stalled;
}

void test_flat_cold_reading_trips() {
    StallDetector d;
    TEST_ASSERT_TRUE(run(d, 62, 25.0f, 0.0f, 93.0f, true));
}

void test_healthy_heating_and_waiting_do_not_trip() {
    StallDetector warming, waiting, holding;
    TEST_ASSERT_FALSE(run(warming, 120, 20.0f, 0.5f, 93.0f, true));
    TEST_ASSERT_FALSE(run(waiting, 600, 25.0f, 0.0f, 93.0f, false)); // other heater has the turn
    TEST_ASSERT_FALSE(run(holding, 600, 93.0f, 0.0f, 93.0f, true));
}

void test_origin_check() {
    TEST_ASSERT_TRUE(isOriginAllowed("", "gaggimate.local"));
    TEST_ASSERT_TRUE(isOriginAllowed("http://gaggimate.local", "gaggimate.local"));
    TEST_ASSERT_TRUE(isOriginAllowed("capacitor://localhost", "192.168.1.5"));
    TEST_ASSERT_TRUE(isOriginAllowed("http://localhost:5173", "192.168.1.5"));
    TEST_ASSERT_FALSE(isOriginAllowed("https://evil.example", "gaggimate.local"));
    TEST_ASSERT_FALSE(isOriginAllowed("http://localhost.evil.example", "gaggimate.local"));
    TEST_ASSERT_FALSE(isOriginAllowed("null", "gaggimate.local"));
}

void test_gauge_touch_maps_arc_to_value() {
    int value;
    // Half dial on the left: 120 to 240 degrees.
    TEST_ASSERT_TRUE(gaugeValueAt(-200, 0, 120, 120, 0, 160, value));
    TEST_ASSERT_EQUAL(80, value);
    TEST_ASSERT_FALSE(gaugeValueAt(0, -200, 120, 120, 0, 160, value));
    TEST_ASSERT_EQUAL(160, value); // dragged past the top
    TEST_ASSERT_FALSE(gaugeValueAt(0, 200, 120, 120, 0, 160, value));
    TEST_ASSERT_EQUAL(0, value); // dragged past the bottom
}

void test_session_cookie_must_match_exactly() {
    TEST_ASSERT_TRUE(hasCookie("gm=abc", "gm=abc"));
    TEST_ASSERT_TRUE(hasCookie("a=1; gm=abc; b=2", "gm=abc"));
    TEST_ASSERT_FALSE(hasCookie("gm=abcd", "gm=abc"));
    TEST_ASSERT_FALSE(hasCookie("xgm=abc", "gm=abc"));
    TEST_ASSERT_FALSE(hasCookie("", "gm=abc"));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_gauge_touch_maps_arc_to_value);
    RUN_TEST(test_session_cookie_must_match_exactly);
    RUN_TEST(test_grind_stops_when_scale_goes_quiet);
    RUN_TEST(test_flat_cold_reading_trips);
    RUN_TEST(test_healthy_heating_and_waiting_do_not_trip);
    RUN_TEST(test_origin_check);
    return UNITY_END();
}
