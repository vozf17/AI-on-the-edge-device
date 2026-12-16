#pragma once

#include <cmath>

namespace AnalogPhaseCorrection {
    // Outside the supported offset range; disabled by default.
    constexpr float Disabled = 2.0f;

    // A positive offset means the upper pointer leads the lower pointer.
    inline bool isEnabled(float offset) {
        return std::isfinite(offset) && offset >= -0.49f && offset <= 0.49f;
    }

    // A lower pointer turn corresponds to one unit of the upper pointer.
    // Return -1 for invalid recognition so the caller can use its legacy path.
    inline int evaluate(float upper, float lower, float offset) {
        if (!isEnabled(offset) || !std::isfinite(upper) || !std::isfinite(lower)
            || upper < 0.0f || upper > 10.0f || lower < 0.0f || lower > 10.0f) {
            return -1;
        }
        const float phase = std::fmod(lower, 10.0f) / 10.0f;
        const int nearest = static_cast<int>(std::floor(upper - phase - offset + 0.5f));
        return (nearest + 10) % 10;
    }
}
