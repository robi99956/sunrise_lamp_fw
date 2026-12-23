#include "duty.h"

#include <cmath>

namespace light {

uint32_t dutyForBrightness(float brightness, float gamma) {
  // Negated comparison so NaN falls through to off rather than past the guard.
  if (!(brightness > 0.0f)) {
    return 0u;
  }
  if (brightness > 1.0f) {
    brightness = 1.0f;
  }

  float fraction = std::pow(brightness, gamma);
  if (fraction < kDutyFloor) {
    fraction = kDutyFloor;
  }

  return static_cast<uint32_t>(std::lround(fraction * kDutyMax));
}

}  // namespace light
