#include <unity.h>

#include <array>
#include <limits>

#include "button.h"

using button::Action;
using button::Binding;
using button::Config;
using button::Context;
using button::Gesture;
using button::kMaxClicks;
using button::Recognizer;

namespace {

constexpr Config kCfg{10u, 500u, 300u};

// Drive the recognizer across a span of time, holding the button at `pressed`
// the whole way, and return the gesture if one completes. Steps in 5 ms so
// debounce and long-press edges are actually crossed rather than jumped over.
std::optional<Gesture> run(Recognizer& r, bool pressed, uint32_t fromMs,
                           uint32_t durationMs) {
  std::optional<Gesture> out;
  for (uint32_t t = 0u; t <= durationMs; t += 5u) {
    const std::optional<Gesture> got = r.update(pressed, fromMs + t);
    if (got.has_value()) {
      out = got;
    }
  }
  return out;
}

}  // namespace

void setUp(void) {}
void tearDown(void) {}

void test_short_click_is_reported_after_the_gap(void) {
  Recognizer r(kCfg);
  TEST_ASSERT_FALSE(run(r, true, 1000u, 100u).has_value());
  const std::optional<Gesture> g = run(r, false, 1100u, 400u);
  TEST_ASSERT_TRUE(g.has_value());
  TEST_ASSERT_EQUAL_UINT8(1u, g->clicks);
  TEST_ASSERT_FALSE(g->lastWasLong);
}

// Actions fire on release. A held button must stay silent however long it is
// held — no part-way triggering.
void test_nothing_is_reported_while_still_held(void) {
  Recognizer r(kCfg);
  TEST_ASSERT_FALSE(run(r, true, 1000u, 5000u).has_value());
}

void test_long_press_is_classified_long(void) {
  Recognizer r(kCfg);
  (void)run(r, true, 1000u, 700u);
  const std::optional<Gesture> g = run(r, false, 1700u, 400u);
  TEST_ASSERT_TRUE(g.has_value());
  TEST_ASSERT_EQUAL_UINT8(1u, g->clicks);
  TEST_ASSERT_TRUE(g->lastWasLong);
}

void test_two_clicks_inside_the_gap_make_one_double_click(void) {
  Recognizer r(kCfg);
  (void)run(r, true, 1000u, 60u);
  (void)run(r, false, 1060u, 100u);
  (void)run(r, true, 1160u, 60u);
  const std::optional<Gesture> g = run(r, false, 1220u, 400u);
  TEST_ASSERT_TRUE(g.has_value());
  TEST_ASSERT_EQUAL_UINT8(2u, g->clicks);
  TEST_ASSERT_FALSE(g->lastWasLong);
}

// Only the last press is classified, which is what makes "click then hold"
// expressible without per-press timing.
void test_click_then_hold_is_two_clicks_with_a_long_tail(void) {
  Recognizer r(kCfg);
  (void)run(r, true, 1000u, 60u);
  (void)run(r, false, 1060u, 100u);
  (void)run(r, true, 1160u, 700u);
  const std::optional<Gesture> g = run(r, false, 1860u, 400u);
  TEST_ASSERT_TRUE(g.has_value());
  TEST_ASSERT_EQUAL_UINT8(2u, g->clicks);
  TEST_ASSERT_TRUE(g->lastWasLong);
}

void test_slow_clicks_are_two_separate_gestures(void) {
  Recognizer r(kCfg);
  (void)run(r, true, 1000u, 60u);
  const std::optional<Gesture> first = run(r, false, 1060u, 400u);
  TEST_ASSERT_TRUE(first.has_value());
  TEST_ASSERT_EQUAL_UINT8(1u, first->clicks);

  (void)run(r, true, 2000u, 60u);
  const std::optional<Gesture> second = run(r, false, 2060u, 400u);
  TEST_ASSERT_TRUE(second.has_value());
  TEST_ASSERT_EQUAL_UINT8(1u, second->clicks);
}

// Contact bounce must not become extra clicks.
void test_bounce_does_not_count_as_clicks(void) {
  Recognizer r(kCfg);
  uint32_t t = 1000u;
  for (int i = 0; i < 6; ++i) {  // 6 transitions, each shorter than debounce
    (void)r.update(i % 2 == 0, t);
    t += 3u;
  }
  (void)run(r, true, t, 60u);
  const std::optional<Gesture> g = run(r, false, t + 60u, 400u);
  TEST_ASSERT_TRUE(g.has_value());
  TEST_ASSERT_EQUAL_UINT8(1u, g->clicks);
}

// millis() wraps every 49.7 days. A lamp that has been up that long must not
// start misreading its own button.
void test_survives_millis_wraparound(void) {
  Recognizer r(kCfg);
  const uint32_t nearMax = std::numeric_limits<uint32_t>::max() - 100u;
  TEST_ASSERT_FALSE(run(r, true, nearMax, 60u).has_value());
  const std::optional<Gesture> g = run(r, false, nearMax + 60u, 400u);
  TEST_ASSERT_TRUE(g.has_value());
  TEST_ASSERT_EQUAL_UINT8(1u, g->clicks);
}

void test_click_count_saturates_instead_of_overflowing(void) {
  Recognizer r(kCfg);
  uint32_t t = 1000u;
  for (int i = 0; i < 40; ++i) {
    (void)run(r, true, t, 40u);
    t += 40u;
    (void)run(r, false, t, 100u);
    t += 100u;
  }
  const std::optional<Gesture> g = run(r, false, t, 400u);
  TEST_ASSERT_TRUE(g.has_value());
  TEST_ASSERT_EQUAL_UINT8(kMaxClicks, g->clicks);
}

constexpr std::array<Binding, 3> kTable{{
    {1u, false, Context::Active, Action::Cancel},
    {1u, true, Context::Idle, Action::StartRamp},
    {2u, false, Context::Any, Action::Cancel},
}};

void test_binding_respects_context(void) {
  const Gesture singleShort{1u, false};
  TEST_ASSERT_TRUE(Action::Cancel ==
                   actionFor(kTable, singleShort, Context::Active));
  TEST_ASSERT_TRUE(Action::None ==
                   actionFor(kTable, singleShort, Context::Idle));
}

void test_binding_any_matches_both_contexts(void) {
  const Gesture doubleShort{2u, false};
  TEST_ASSERT_TRUE(Action::Cancel ==
                   actionFor(kTable, doubleShort, Context::Idle));
  TEST_ASSERT_TRUE(Action::Cancel ==
                   actionFor(kTable, doubleShort, Context::Active));
}

void test_binding_distinguishes_long_from_short(void) {
  TEST_ASSERT_TRUE(Action::StartRamp ==
                   actionFor(kTable, Gesture{1u, true}, Context::Idle));
  TEST_ASSERT_TRUE(Action::None ==
                   actionFor(kTable, Gesture{1u, false}, Context::Idle));
}

void test_unbound_gesture_does_nothing(void) {
  TEST_ASSERT_TRUE(Action::None ==
                   actionFor(kTable, Gesture{5u, false}, Context::Any));
}

int main(int, char **) {
  UNITY_BEGIN();
  RUN_TEST(test_short_click_is_reported_after_the_gap);
  RUN_TEST(test_nothing_is_reported_while_still_held);
  RUN_TEST(test_long_press_is_classified_long);
  RUN_TEST(test_two_clicks_inside_the_gap_make_one_double_click);
  RUN_TEST(test_click_then_hold_is_two_clicks_with_a_long_tail);
  RUN_TEST(test_slow_clicks_are_two_separate_gestures);
  RUN_TEST(test_bounce_does_not_count_as_clicks);
  RUN_TEST(test_survives_millis_wraparound);
  RUN_TEST(test_click_count_saturates_instead_of_overflowing);
  RUN_TEST(test_binding_respects_context);
  RUN_TEST(test_binding_any_matches_both_contexts);
  RUN_TEST(test_binding_distinguishes_long_from_short);
  RUN_TEST(test_unbound_gesture_does_nothing);
  return UNITY_END();
}
