#include <unity.h>

#include <limits>

#include "ramp.h"

using light::ChannelSet;
using light::kKeyframeCount;
using light::kSunrise;
using light::rampAt;

namespace {

float total(const ChannelSet& c) { return c.r + c.g + c.b + c.ww + c.cw; }
float white(const ChannelSet& c) { return c.ww + c.cw; }

}  // namespace

void setUp(void) {}
void tearDown(void) {}

void test_starts_dark(void) {
  TEST_ASSERT_EQUAL_FLOAT(0.0f, total(rampAt(0.0f)));
}

void test_ends_at_full_white(void) {
  const ChannelSet end = rampAt(1.0f);
  TEST_ASSERT_EQUAL_FLOAT(1.0f, end.ww);
  TEST_ASSERT_EQUAL_FLOAT(1.0f, end.cw);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, end.r);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, end.g);
}

// A bad value must darken the lamp, never light it.
void test_nan_is_dark(void) {
  TEST_ASSERT_EQUAL_FLOAT(
      0.0f, total(rampAt(std::numeric_limits<float>::quiet_NaN())));
}

void test_out_of_range_clamps_to_endpoints(void) {
  TEST_ASSERT_EQUAL_FLOAT(0.0f, total(rampAt(-3.0f)));
  TEST_ASSERT_EQUAL_FLOAT(total(rampAt(1.0f)), total(rampAt(7.0f)));
}

// The lamp must never get dimmer part-way through a sunrise.
void test_total_output_never_decreases(void) {
  float previous = -1.0f;
  for (int i = 0; i <= 1000; ++i) {
    const float t = static_cast<float>(i) / 1000.0f;
    const float now = total(rampAt(t));
    TEST_ASSERT_GREATER_OR_EQUAL_FLOAT(previous, now);
    previous = now;
  }
}

// White content only ever grows: the ramp warms toward daylight and never
// retreats back down the colour temperature scale.
void test_white_content_never_decreases(void) {
  float previous = -1.0f;
  for (int i = 0; i <= 1000; ++i) {
    const float t = static_cast<float>(i) / 1000.0f;
    const float now = white(rampAt(t));
    TEST_ASSERT_GREATER_OR_EQUAL_FLOAT(previous, now);
    previous = now;
  }
}

// Blue is the most melatonin-suppressing part of the range; the cool white
// channel covers the blue end by itself. If this ever fires, someone has
// changed the colour path's intent, not just its numbers.
void test_blue_is_never_used(void) {
  for (int i = 0; i <= 1000; ++i) {
    const float t = static_cast<float>(i) / 1000.0f;
    TEST_ASSERT_EQUAL_FLOAT(0.0f, rampAt(t).b);
  }
}

// Cool white is what makes the light feel like daylight. It must not appear
// while the sunrise is still supposed to look like a sunrise.
void test_cool_white_stays_out_of_the_early_ramp(void) {
  for (int i = 0; i <= 650; ++i) {
    const float t = static_cast<float>(i) / 1000.0f;
    TEST_ASSERT_EQUAL_FLOAT(0.0f, rampAt(t).cw);
  }
}

// Red must carry the bottom of the ramp alone — below 2700 K the white
// channels physically cannot help, and this is the whole reason for RGB.
void test_red_leads_the_bottom_of_the_ramp(void) {
  const ChannelSet early = rampAt(0.15f);
  TEST_ASSERT_TRUE(early.r > 0.0f);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, early.ww);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, early.cw);
}

void test_keyframes_are_ordered_and_span_the_whole_ramp(void) {
  TEST_ASSERT_EQUAL_FLOAT(0.0f, kSunrise.front().progress);
  TEST_ASSERT_EQUAL_FLOAT(1.0f, kSunrise.back().progress);
  for (std::size_t i = 1; i < kKeyframeCount; ++i) {
    TEST_ASSERT_TRUE(kSunrise[i].progress > kSunrise[i - 1].progress);
  }
}

// Interpolation must actually hit the keyframes it interpolates between.
void test_sampling_a_keyframe_returns_it(void) {
  for (std::size_t i = 0; i < kKeyframeCount; ++i) {
    const ChannelSet got = rampAt(kSunrise[i].progress);
    TEST_ASSERT_EQUAL_FLOAT(kSunrise[i].channels.r, got.r);
    TEST_ASSERT_EQUAL_FLOAT(kSunrise[i].channels.ww, got.ww);
    TEST_ASSERT_EQUAL_FLOAT(kSunrise[i].channels.cw, got.cw);
  }
}

int main(int, char **) {
  UNITY_BEGIN();
  RUN_TEST(test_starts_dark);
  RUN_TEST(test_ends_at_full_white);
  RUN_TEST(test_nan_is_dark);
  RUN_TEST(test_out_of_range_clamps_to_endpoints);
  RUN_TEST(test_total_output_never_decreases);
  RUN_TEST(test_white_content_never_decreases);
  RUN_TEST(test_blue_is_never_used);
  RUN_TEST(test_cool_white_stays_out_of_the_early_ramp);
  RUN_TEST(test_red_leads_the_bottom_of_the_ramp);
  RUN_TEST(test_keyframes_are_ordered_and_span_the_whole_ramp);
  RUN_TEST(test_sampling_a_keyframe_returns_it);
  return UNITY_END();
}
