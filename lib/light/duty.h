#pragma once

#include <cstdint>

// Brightness-to-PWM mapping. Pure maths, no Arduino — so it can be tested on
// the host, which is the only verification available without the lamp.

namespace light {

// LEDC resolution. 14 bits is the ESP32-C3 maximum; at 2 kHz it costs 32.7 MHz
// of the peripheral's 80 MHz budget. See docs/power-stage.md.
// uint8_t, not int: this is passed straight to ledcAttach's resolution
// parameter, and -Wconversion rejects the narrowing otherwise.
inline constexpr uint8_t kDutyBits = 14;
inline constexpr uint32_t kDutyMax = (1u << kDutyBits) - 1u;

// The lowest duty the power stage reproduces faithfully, as a fraction of full
// scale. Set by MOSFET switching time, NOT by PWM resolution: one LSB at 2 kHz
// is 30 ns and no gate driven from a C3 pin follows that.
//
// This number is calculated, never measured — TODO-RK-002. If the real
// switching edge is slower than the assumed 400-500 ns, this is optimistic and
// the sunrise starts too bright.
inline constexpr float kDutyFloor = 0.001f;  // 0.1%

// Maps perceptual brightness [0, 1] to an LEDC duty value.
//
// Zero is a hard off. Any brightness above zero that would land below
// kDutyFloor is lifted to the floor instead, because the hardware cannot
// render anything between the two — so the ramp has a visible first step, and
// pretending otherwise would just produce flicker. Out-of-range and NaN inputs
// are treated as off rather than clamped upward: for a lamp over a bed, the
// safe interpretation of a bad value is darkness.
uint32_t dutyForBrightness(float brightness, float gamma = 2.8f);

}  // namespace light
