#ifndef STALLDETECTOR_H
#define STALLDETECTOR_H

#include <cstdint>

// Catches a temperature sensor that slipped off the boiler: the heater is on, the reading stays cold and flat.
// shortcut: a loose sensor still reading above COLD_LIMIT_C is not caught; needs a rate model to go further.
class StallDetector {
  public:
    static constexpr uint32_t ON_TIME_LIMIT_MS = 60000;
    static constexpr float MIN_RISE_C = 5.0f;
    static constexpr float COLD_LIMIT_C = 60.0f;
    static constexpr float SETPOINT_MARGIN_C = 20.0f;

    // Call regularly; heaterOn is the real relay state, so a heater waiting for its turn does not count.
    bool stalled(float temperature, float setpoint, bool heaterOn, uint32_t nowMs) {
        const uint32_t elapsed = nowMs - lastMs;
        lastMs = nowMs;
        const bool cold = temperature < COLD_LIMIT_C && temperature < setpoint - SETPOINT_MARGIN_C;
        if (!cold || !armed || temperature >= startTemp + MIN_RISE_C) {
            armed = cold;
            startTemp = temperature;
            onMs = 0;
            return false;
        }
        if (heaterOn)
            onMs += elapsed;
        return onMs >= ON_TIME_LIMIT_MS;
    }

    void reset() { armed = false; }

  private:
    bool armed = false;
    float startTemp = 0.0f;
    uint32_t onMs = 0;
    uint32_t lastMs = 0;
};

#endif // STALLDETECTOR_H
