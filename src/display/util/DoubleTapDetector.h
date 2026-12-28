#pragma once
#include <cmath>
#include <cstdint>

// Spots two quick finger taps on a scale: two bumps in the weight, after which it is back where it was.
// Scales smooth their readings, so the weight need not fall all the way back between the two bumps.
// Beans or cups that are put down stay on the scale, so they never count.
// shortcut: thresholds are estimates not tried on a real scale, tune them if taps are missed or misfire.
class DoubleTapDetector {
  public:
    static constexpr float BUMP_G = 3.0f;
    static constexpr float SETTLED_G = 1.0f;
    static constexpr uint32_t MAX_HOLD_MS = 700; // a finger lets go sooner than a cup is lifted again
    static constexpr uint32_t MAX_GESTURE_MS = 2000;

    // Returns true on the sample that completes a double tap.
    bool feed(float weight, uint32_t now) {
        if (!active) {
            if (primed && weight - base >= BUMP_G) {
                active = rising = true;
                startedAt = roseAt = now;
                extreme = weight;
                bumps = 0;
            } else {
                base = weight;
                primed = true;
            }
            return false;
        }
        if (now - startedAt > MAX_GESTURE_MS) { // one tap only, or something was put down
            active = false;
            base = weight;
            return false;
        }
        // extreme is the peak while rising and the trough while falling
        if (rising ? weight > extreme : weight < extreme) {
            extreme = weight;
        } else if (std::fabs(weight - extreme) >= BUMP_G) {
            if (rising) {
                if (now - roseAt > MAX_HOLD_MS) {
                    active = false;
                    base = weight;
                    return false;
                }
                bumps++;
            } else {
                roseAt = now;
            }
            rising = !rising;
            extreme = weight;
        }
        if (bumps < 2 || std::fabs(weight - base) > SETTLED_G)
            return false;
        active = false;
        return bumps == 2;
    }

  private:
    float base = 0.0f, extreme = 0.0f;
    uint32_t startedAt = 0, roseAt = 0;
    int bumps = 0;
    bool primed = false, active = false, rising = false;
};
