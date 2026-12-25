#include "ramp.h"

namespace light {

// The intended sunrise, as a path through colour and brightness together.
//
// Below about 2700 K the white channels cannot reach — a warm white LED is as
// warm as it gets — so the first two thirds of this ramp are carried by red
// and green, which is the entire reason this build uses a 5-in-1 strip instead
// of tunable white. Red leads, green follows to widen red into amber, warm
// white takes over as the colour passes 2700 K, and cool white only joins at
// the end to reach daylight.
//
// Blue stays at zero throughout. The cool white channel already supplies the
// blue end of the spectrum, and blue is the most melatonin-suppressing part of
// the visible range — it has no business appearing early in a wake-up ramp.
//
// THESE NUMBERS ARE PROVISIONAL. They describe intent, not measured output:
// nothing here has been seen on the real strip, and the crossover points in
// particular will want moving once Robert can watch an actual sunrise on the
// wall. Treat them as the thing to tune, not as settled.
const std::array<Keyframe, kKeyframeCount> kSunrise = {{
    //  progress     r      g      b     ww     cw
    {0.00f, {0.00f, 0.00f, 0.00f, 0.00f, 0.00f}},  // off
    {0.05f, {0.03f, 0.00f, 0.00f, 0.00f, 0.00f}},  // first deep red glow
    {0.25f, {0.25f, 0.02f, 0.00f, 0.00f, 0.00f}},  // deep amber
    {0.45f, {0.55f, 0.12f, 0.00f, 0.10f, 0.00f}},  // amber, warm white enters
    {0.65f, {0.45f, 0.18f, 0.00f, 0.45f, 0.00f}},  // warm white leads
    {0.85f, {0.20f, 0.10f, 0.00f, 0.85f, 0.25f}},  // cool white enters
    {1.00f, {0.00f, 0.00f, 0.00f, 1.00f, 1.00f}},  // full daylight
}};

namespace {

constexpr float mix(float a, float b, float t) { return a + (b - a) * t; }

constexpr ChannelSet mixChannels(const ChannelSet& a, const ChannelSet& b,
                                 float t) {
  return ChannelSet{mix(a.r, b.r, t), mix(a.g, b.g, t), mix(a.b, b.b, t),
                    mix(a.ww, b.ww, t), mix(a.cw, b.cw, t)};
}

}  // namespace

ChannelSet rampAt(float progress) {
  // Negated comparison so NaN falls through to the dark end rather than past
  // the guard.
  if (!(progress > 0.0f)) {
    return kSunrise.front().channels;
  }
  if (progress >= 1.0f) {
    return kSunrise.back().channels;
  }

  for (std::size_t i = 1; i < kKeyframeCount; ++i) {
    const Keyframe& hi = kSunrise[i];
    if (progress <= hi.progress) {
      const Keyframe& lo = kSunrise[i - 1];
      const float t = (progress - lo.progress) / (hi.progress - lo.progress);
      return mixChannels(lo.channels, hi.channels, t);
    }
  }

  return kSunrise.back().channels;
}

}  // namespace light
