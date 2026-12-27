#pragma once

#include <math.h>

// Value under a touch at (dx, dy) from the centre of a round dial. Angles are in degrees, clockwise from 3 o'clock, as in lv_meter.
// Returns false outside the dial's arc; value is then the nearer end, so a drag past an end stays there.
inline bool gaugeValueAt(int dx, int dy, int rotation, int range, int min, int max, int &value) {
    const float angle = atan2f(static_cast<float>(dy), static_cast<float>(dx)) * 57.29578f;
    const float rel = fmodf(angle - rotation + 720.0f, 360.0f);
    const bool onArc = rel <= range;
    const float along = onArc ? rel / range : (rel < (360 + range) / 2.0f ? 1.0f : 0.0f);
    value = min + static_cast<int>(lroundf(along * (max - min)));
    return onArc;
}
