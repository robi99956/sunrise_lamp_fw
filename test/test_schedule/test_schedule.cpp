#include <unity.h>

#include <array>

#include "schedule.h"

using schedule::Alarm;
using schedule::kSecondsPerDay;
using schedule::Phase;
using schedule::Session;
using schedule::State;
using schedule::weekdayOf;

namespace {

// 2026-12-28 is a Monday. Day index since the Unix epoch.
constexpr uint32_t kMonday2026 = 20815u;

constexpr uint8_t kMon = 1u << 0;
constexpr uint8_t kTue = 1u << 1;
constexpr uint8_t kSat = 1u << 5;
constexpr uint8_t kSun = 1u << 6;
constexpr uint8_t kWeekdays = kMon | kTue | (1u << 2) | (1u << 3) | (1u << 4);

constexpr uint32_t at(uint32_t day, uint32_t hour, uint32_t minute) {
  return day * kSecondsPerDay + hour * 3600u + minute * 60u;
}

// Full brightness 07:00 on weekdays, 30 min ramp, 10 min hold.
constexpr std::array<Alarm, 1> kWeekdayAlarm{{
    {7u, 0u, kWeekdays, 30u, 10u, true},
}};

// Drive past the first update so the reboot-cancels rule does not swallow the
// case under test. Returns the session ready for use.
void settle(Session& s, uint32_t quietTime) {
  (void)s.update(quietTime, kWeekdayAlarm);
}

}  // namespace

void setUp(void) {}
void tearDown(void) {}

void test_weekday_numbering_starts_on_monday(void) {
  TEST_ASSERT_EQUAL_UINT8(0u, weekdayOf(kMonday2026));
  TEST_ASSERT_EQUAL_UINT8(6u, weekdayOf(kMonday2026 + 6u));
  TEST_ASSERT_EQUAL_UINT8(0u, weekdayOf(kMonday2026 + 7u));
}

void test_idle_well_before_the_alarm(void) {
  Session s;
  const State st = s.update(at(kMonday2026, 3u, 0u), kWeekdayAlarm);
  TEST_ASSERT_TRUE(Phase::Idle == st.phase);
}

// The alarm time is when the ramp ENDS. A 30-minute ramp for a 07:00 alarm
// must be starting at 06:30, not finishing then.
void test_ramp_starts_one_duration_before_the_alarm(void) {
  Session s;
  settle(s, at(kMonday2026, 3u, 0u));
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026, 6u, 29u), kWeekdayAlarm).phase);
  const State st = s.update(at(kMonday2026, 6u, 30u), kWeekdayAlarm);
  TEST_ASSERT_TRUE(Phase::Ramping == st.phase);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, st.progress);
}

void test_progress_is_half_way_at_the_midpoint(void) {
  Session s;
  settle(s, at(kMonday2026, 3u, 0u));
  const State st = s.update(at(kMonday2026, 6u, 45u), kWeekdayAlarm);
  TEST_ASSERT_TRUE(Phase::Ramping == st.phase);
  TEST_ASSERT_EQUAL_FLOAT(0.5f, st.progress);
}

void test_holds_at_full_from_the_alarm_time(void) {
  Session s;
  settle(s, at(kMonday2026, 3u, 0u));
  const State st = s.update(at(kMonday2026, 7u, 0u), kWeekdayAlarm);
  TEST_ASSERT_TRUE(Phase::Holding == st.phase);
  TEST_ASSERT_EQUAL_FLOAT(1.0f, st.progress);
}

void test_goes_dark_when_the_hold_expires(void) {
  Session s;
  settle(s, at(kMonday2026, 3u, 0u));
  TEST_ASSERT_TRUE(Phase::Holding ==
                   s.update(at(kMonday2026, 7u, 9u), kWeekdayAlarm).phase);
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026, 7u, 10u), kWeekdayAlarm).phase);
}

void test_weekday_mask_is_respected(void) {
  Session s;
  const uint32_t saturday = kMonday2026 + 5u;
  settle(s, at(saturday, 3u, 0u));
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(saturday, 6u, 45u), kWeekdayAlarm).phase);
}

// An alarm just after midnight has a ramp that begins the previous evening,
// and the weekday mask applies to the day the alarm goes off.
void test_ramp_can_begin_the_previous_day(void) {
  constexpr std::array<Alarm, 1> justAfterMidnight{{
      {0u, 15u, kTue, 30u, 10u, true},
  }};
  Session s;
  (void)s.update(at(kMonday2026, 12u, 0u), justAfterMidnight);
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026, 23u, 40u), justAfterMidnight).phase);
  // 23:45 Monday is the ramp start; 00:00 Tuesday is half way to the 00:15
  // alarm.
  TEST_ASSERT_TRUE(
      Phase::Ramping ==
      s.update(at(kMonday2026, 23u, 50u), justAfterMidnight).phase);
  const State st = s.update(at(kMonday2026 + 1u, 0u, 0u), justAfterMidnight);
  TEST_ASSERT_TRUE(Phase::Ramping == st.phase);
  TEST_ASSERT_EQUAL_FLOAT(0.5f, st.progress);
}

// The mirror case: a late alarm whose hold runs past midnight.
void test_hold_can_run_past_midnight(void) {
  constexpr std::array<Alarm, 1> lateAlarm{{
      {23u, 50u, kMon, 10u, 30u, true},
  }};
  Session s;
  (void)s.update(at(kMonday2026, 12u, 0u), lateAlarm);
  TEST_ASSERT_TRUE(Phase::Holding ==
                   s.update(at(kMonday2026, 23u, 55u), lateAlarm).phase);
  TEST_ASSERT_TRUE(Phase::Holding ==
                   s.update(at(kMonday2026 + 1u, 0u, 10u), lateAlarm).phase);
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026 + 1u, 0u, 20u), lateAlarm).phase);
}

void test_disabled_alarm_never_fires(void) {
  constexpr std::array<Alarm, 1> off{{{7u, 0u, kWeekdays, 30u, 10u, false}}};
  Session s;
  (void)s.update(at(kMonday2026, 3u, 0u), off);
  TEST_ASSERT_TRUE(Phase::Idle == s.update(at(kMonday2026, 6u, 45u), off).phase);
}

void test_cancel_stops_the_current_occurrence(void) {
  Session s;
  settle(s, at(kMonday2026, 3u, 0u));
  TEST_ASSERT_TRUE(Phase::Ramping ==
                   s.update(at(kMonday2026, 6u, 45u), kWeekdayAlarm).phase);
  s.cancel(at(kMonday2026, 6u, 45u), kWeekdayAlarm);
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026, 6u, 50u), kWeekdayAlarm).phase);
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026, 7u, 5u), kWeekdayAlarm).phase);
}

// Cancelling today must not disarm tomorrow.
void test_cancel_does_not_affect_tomorrow(void) {
  Session s;
  settle(s, at(kMonday2026, 3u, 0u));
  (void)s.update(at(kMonday2026, 6u, 45u), kWeekdayAlarm);
  s.cancel(at(kMonday2026, 6u, 45u), kWeekdayAlarm);
  const State tomorrow =
      s.update(at(kMonday2026 + 1u, 6u, 45u), kWeekdayAlarm);
  TEST_ASSERT_TRUE(Phase::Ramping == tomorrow.phase);
  TEST_ASSERT_EQUAL_FLOAT(0.5f, tomorrow.progress);
}

void test_cancel_while_idle_does_nothing_harmful(void) {
  Session s;
  settle(s, at(kMonday2026, 3u, 0u));
  s.cancel(at(kMonday2026, 3u, 5u), kWeekdayAlarm);
  TEST_ASSERT_TRUE(Phase::Ramping ==
                   s.update(at(kMonday2026, 6u, 45u), kWeekdayAlarm).phase);
}

// A reboot part-way through a ramp ends it: the lamp cannot trust its clock
// straight after a power cut. See TODO-RK-005.
void test_booting_mid_ramp_cancels_it(void) {
  Session s;  // fresh, as after a reset
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026, 6u, 45u), kWeekdayAlarm).phase);
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026, 7u, 5u), kWeekdayAlarm).phase);
}

void test_booting_before_the_alarm_leaves_it_armed(void) {
  Session s;
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026, 6u, 0u), kWeekdayAlarm).phase);
  TEST_ASSERT_TRUE(Phase::Ramping ==
                   s.update(at(kMonday2026, 6u, 45u), kWeekdayAlarm).phase);
}

void test_manual_ramp_runs_and_expires(void) {
  Session s;
  settle(s, at(kMonday2026, 20u, 0u));
  s.startManual(at(kMonday2026, 20u, 0u), 20u, 5u);
  TEST_ASSERT_TRUE(s.manualRunning());

  const State mid = s.update(at(kMonday2026, 20u, 10u), kWeekdayAlarm);
  TEST_ASSERT_TRUE(Phase::Ramping == mid.phase);
  TEST_ASSERT_EQUAL_FLOAT(0.5f, mid.progress);

  TEST_ASSERT_TRUE(Phase::Holding ==
                   s.update(at(kMonday2026, 20u, 22u), kWeekdayAlarm).phase);
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026, 20u, 25u), kWeekdayAlarm).phase);
  TEST_ASSERT_FALSE(s.manualRunning());
}

void test_cancel_stops_a_manual_ramp(void) {
  Session s;
  settle(s, at(kMonday2026, 20u, 0u));
  s.startManual(at(kMonday2026, 20u, 0u), 20u, 5u);
  s.cancel(at(kMonday2026, 20u, 5u), kWeekdayAlarm);
  TEST_ASSERT_FALSE(s.manualRunning());
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026, 20u, 10u), kWeekdayAlarm).phase);
}

// Cancelling a manual run must not also eat the next real alarm.
void test_cancelling_a_manual_ramp_leaves_the_alarm_armed(void) {
  Session s;
  settle(s, at(kMonday2026, 3u, 0u));
  s.startManual(at(kMonday2026, 3u, 0u), 20u, 5u);
  s.cancel(at(kMonday2026, 3u, 5u), kWeekdayAlarm);
  TEST_ASSERT_TRUE(Phase::Ramping ==
                   s.update(at(kMonday2026, 6u, 45u), kWeekdayAlarm).phase);
}

void test_zero_length_ramp_goes_straight_to_hold(void) {
  constexpr std::array<Alarm, 1> instant{{{7u, 0u, kWeekdays, 0u, 10u, true}}};
  Session s;
  (void)s.update(at(kMonday2026, 3u, 0u), instant);
  const State st = s.update(at(kMonday2026, 7u, 0u), instant);
  TEST_ASSERT_TRUE(Phase::Holding == st.phase);
  TEST_ASSERT_EQUAL_FLOAT(1.0f, st.progress);
}

// Two alarms whose windows overlap, with the shorter one listed FIRST so that
// table order and chronology disagree:
//   A  06:30, 5 min ramp   -> 06:25..06:30
//   B  07:00, 60 min ramp  -> 06:00..07:00
constexpr std::array<Alarm, 2> kOverlapping{{
    {6u, 30u, kMon, 5u, 0u, true},
    {7u, 0u, kMon, 60u, 0u, true},
}};

// Brightest wins: the output is never worse than any single active alarm
// would have given on its own. Before this rule, a second window hijacked the
// lamp the moment it opened and dropped a third-finished sunrise to pitch
// dark at 06:25.
void test_overlap_is_never_worse_than_either_alarm_alone(void) {
  Session s;
  (void)s.update(at(kMonday2026, 3u, 0u), kOverlapping);
  for (uint32_t minute = 0u; minute <= 59u; ++minute) {
    const State st = s.update(at(kMonday2026, 6u, minute), kOverlapping);
    TEST_ASSERT_TRUE(Phase::Ramping == st.phase);
    // B alone, ramping 06:00 -> 07:00.
    const float bAlone = static_cast<float>(minute) / 60.0f;
    TEST_ASSERT_GREATER_OR_EQUAL_FLOAT(bAlone, st.progress);
  }
}

// Known, accepted consequence of brightest-wins: output is the maximum at
// each instant, which can step DOWN when the brighter window ends. Here the
// short 06:30 alarm has no hold, so at 06:30 it vanishes and the long ramp
// takes over lower than where the short one finished.
//
// This is not monotonic and is not meant to be. Making it so would need a
// latch, and a latch then needs a rule for when to release — at which point
// the lamp stops following its own schedule. The configuration that triggers
// it (a short zero-hold alarm nested inside a long one) is odd enough to live
// with.
void test_a_short_alarm_ending_inside_a_long_one_steps_down(void) {
  Session s;
  (void)s.update(at(kMonday2026, 3u, 0u), kOverlapping);
  const State before = s.update(at(kMonday2026, 6u, 29u), kOverlapping);
  const State after = s.update(at(kMonday2026, 6u, 30u), kOverlapping);
  TEST_ASSERT_EQUAL_FLOAT(0.8f, before.progress);   // short alarm, 4/5 up
  TEST_ASSERT_EQUAL_FLOAT(0.5f, after.progress);    // long ramp alone, 30/60
}

void test_overlap_follows_the_furthest_along_window(void) {
  Session s;
  (void)s.update(at(kMonday2026, 3u, 0u), kOverlapping);
  // 06:27 is 2 min into A's 5 min ramp (0.4) but 27 min into B's 60 (0.45).
  const State st = s.update(at(kMonday2026, 6u, 27u), kOverlapping);
  TEST_ASSERT_EQUAL_FLOAT(0.45f, st.progress);
}

// Cancelling used to stop one occurrence only, and the lamp came back on
// minutes later when a sibling alarm became the active one.
void test_cancel_stops_every_overlapping_occurrence(void) {
  Session s;
  (void)s.update(at(kMonday2026, 3u, 0u), kOverlapping);
  (void)s.update(at(kMonday2026, 6u, 26u), kOverlapping);
  s.cancel(at(kMonday2026, 6u, 26u), kOverlapping);
  for (uint32_t minute = 27u; minute <= 59u; ++minute) {
    TEST_ASSERT_TRUE(
        Phase::Idle ==
        s.update(at(kMonday2026, 6u, minute), kOverlapping).phase);
  }
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026, 7u, 0u), kOverlapping).phase);
}

void test_cancel_with_overlap_still_leaves_tomorrow_armed(void) {
  Session s;
  (void)s.update(at(kMonday2026, 3u, 0u), kOverlapping);
  s.cancel(at(kMonday2026, 6u, 26u), kOverlapping);
  TEST_ASSERT_TRUE(
      Phase::Ramping ==
      s.update(at(kMonday2026 + 7u, 6u, 30u), kOverlapping).phase);
}

// A manual run and an alarm can be live together; cancel must end both,
// otherwise killing one hands the lamp straight to the other.
void test_cancel_stops_a_manual_run_overlapping_an_alarm(void) {
  Session s;
  (void)s.update(at(kMonday2026, 3u, 0u), kWeekdayAlarm);
  s.startManual(at(kMonday2026, 6u, 40u), 20u, 5u);
  s.cancel(at(kMonday2026, 6u, 45u), kWeekdayAlarm);
  TEST_ASSERT_FALSE(s.manualRunning());
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026, 6u, 50u), kWeekdayAlarm).phase);
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026, 7u, 5u), kWeekdayAlarm).phase);
}

void test_weekend_alarm_fires_only_at_the_weekend(void) {
  constexpr std::array<Alarm, 1> weekend{{
      {9u, 0u, static_cast<uint8_t>(kSat | kSun), 30u, 10u, true},
  }};
  Session s;
  (void)s.update(at(kMonday2026, 3u, 0u), weekend);
  TEST_ASSERT_TRUE(Phase::Idle ==
                   s.update(at(kMonday2026, 8u, 45u), weekend).phase);
  TEST_ASSERT_TRUE(Phase::Ramping ==
                   s.update(at(kMonday2026 + 5u, 8u, 45u), weekend).phase);
}

int main(int, char **) {
  UNITY_BEGIN();
  RUN_TEST(test_weekday_numbering_starts_on_monday);
  RUN_TEST(test_idle_well_before_the_alarm);
  RUN_TEST(test_ramp_starts_one_duration_before_the_alarm);
  RUN_TEST(test_progress_is_half_way_at_the_midpoint);
  RUN_TEST(test_holds_at_full_from_the_alarm_time);
  RUN_TEST(test_goes_dark_when_the_hold_expires);
  RUN_TEST(test_weekday_mask_is_respected);
  RUN_TEST(test_ramp_can_begin_the_previous_day);
  RUN_TEST(test_hold_can_run_past_midnight);
  RUN_TEST(test_disabled_alarm_never_fires);
  RUN_TEST(test_cancel_stops_the_current_occurrence);
  RUN_TEST(test_cancel_does_not_affect_tomorrow);
  RUN_TEST(test_cancel_while_idle_does_nothing_harmful);
  RUN_TEST(test_booting_mid_ramp_cancels_it);
  RUN_TEST(test_booting_before_the_alarm_leaves_it_armed);
  RUN_TEST(test_manual_ramp_runs_and_expires);
  RUN_TEST(test_cancel_stops_a_manual_ramp);
  RUN_TEST(test_cancelling_a_manual_ramp_leaves_the_alarm_armed);
  RUN_TEST(test_zero_length_ramp_goes_straight_to_hold);
  RUN_TEST(test_overlap_is_never_worse_than_either_alarm_alone);
  RUN_TEST(test_a_short_alarm_ending_inside_a_long_one_steps_down);
  RUN_TEST(test_overlap_follows_the_furthest_along_window);
  RUN_TEST(test_cancel_stops_every_overlapping_occurrence);
  RUN_TEST(test_cancel_with_overlap_still_leaves_tomorrow_armed);
  RUN_TEST(test_cancel_stops_a_manual_run_overlapping_an_alarm);
  RUN_TEST(test_weekend_alarm_fires_only_at_the_weekend);
  return UNITY_END();
}
