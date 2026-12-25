#pragma once

#include <array>
#include <cstddef>

// The sunrise colour path. Pure maths, no Arduino, no time — given a position
// along the ramp it returns what each channel should be doing. What drives
// `progress` (clock, alarms, hold, cancellation) lives elsewhere.

namespace light {

// Perceptual brightness per channel, 0..1. These are NOT duty cycles — feed
// each one through dutyForBrightness() to get what LEDC wants.
struct ChannelSet {
  float r;
  float g;
  float b;
  float ww;
  float cw;
};

// progress 0 = ramp start (dark), 1 = full daylight. Values outside [0, 1],
// and NaN, are treated as the nearest endpoint — with NaN resolving to 0, so a
// bad value darkens the lamp rather than lighting it.
ChannelSet rampAt(float progress);

// The keyframes `rampAt` interpolates between, exposed so tests can assert
// against the intended shape rather than against interpolated samples.
struct Keyframe {
  float progress;
  ChannelSet channels;
};

inline constexpr std::size_t kKeyframeCount = 7;
extern const std::array<Keyframe, kKeyframeCount> kSunrise;

}  // namespace light
