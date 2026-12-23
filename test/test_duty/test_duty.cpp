#include <unity.h>

#include <cmath>
#include <limits>

#include "duty.h"

using light::dutyForBrightness;
using light::kDutyFloor;
using light::kDutyMax;

namespace {

uint32_t floorDuty() {
  return static_cast<uint32_t>(std::lround(kDutyFloor * kDutyMax));
}

}  // namespace

void setUp(void) {}
void tearDown(void) {}

void test_zero_is_hard_off(void) {
  TEST_ASSERT_EQUAL_UINT32(0u, dutyForBrightness(0.0f));
}

void test_full_brightness_is_max_duty(void) {
  TEST_ASSERT_EQUAL_UINT32(kDutyMax, dutyForBrightness(1.0f));
}

void test_above_one_clamps_to_max(void) {
  TEST_ASSERT_EQUAL_UINT32(kDutyMax, dutyForBrightness(4.2f));
}

// A bad value must darken the lamp, never light it. This hangs over a bed.
void test_negative_is_off(void) {
  TEST_ASSERT_EQUAL_UINT32(0u, dutyForBrightness(-0.5f));
}

void test_nan_is_off(void) {
  TEST_ASSERT_EQUAL_UINT32(
      0u, dutyForBrightness(std::numeric_limits<float>::quiet_NaN()));
}

// The hardware cannot render anything between off and the floor, so neither
// may this function.
void test_never_lands_between_off_and_floor(void) {
  const uint32_t floorValue = floorDuty();
  for (int i = 0; i <= 1000; ++i) {
    const uint32_t duty = dutyForBrightness(static_cast<float>(i) / 1000.0f);
    if (duty != 0u) {
      TEST_ASSERT_GREATER_OR_EQUAL_UINT32(floorValue, duty);
    }
  }
}

void test_monotonic_non_decreasing(void) {
  uint32_t previous = 0u;
  for (int i = 0; i <= 1000; ++i) {
    const uint32_t duty = dutyForBrightness(static_cast<float>(i) / 1000.0f);
    TEST_ASSERT_GREATER_OR_EQUAL_UINT32(previous, duty);
    previous = duty;
  }
}

// Gamma is the point of this function: perceptual half must be far below
// half duty, or the ramp spends its whole length in the top of the range.
void test_gamma_darkens_the_midpoint(void) {
  TEST_ASSERT_LESS_THAN_UINT32(kDutyMax / 4u, dutyForBrightness(0.5f));
}

int main(int, char **) {
  UNITY_BEGIN();
  RUN_TEST(test_zero_is_hard_off);
  RUN_TEST(test_full_brightness_is_max_duty);
  RUN_TEST(test_above_one_clamps_to_max);
  RUN_TEST(test_negative_is_off);
  RUN_TEST(test_nan_is_off);
  RUN_TEST(test_never_lands_between_off_and_floor);
  RUN_TEST(test_monotonic_non_decreasing);
  RUN_TEST(test_gamma_darkens_the_midpoint);
  return UNITY_END();
}
