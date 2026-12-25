#pragma once

#include <cstdint>
#include <optional>
#include <span>

// Turns the clock into a position along the ramp. Pure logic: no RTC, no NTP,
// no NVS, no LEDs. The caller supplies the current local time and the alarm
// table; this decides what the lamp should be doing and how far through.
//
// The colour path itself is light::rampAt — this unit never touches channels.

namespace schedule {

inline constexpr uint32_t kSecondsPerDay = 86400u;

// Bit 0 is Monday. 1970-01-01 was a Thursday, which is where the +3 in
// weekdayOf comes from.
inline constexpr uint8_t kMonday = 0u;

struct Alarm {
  uint8_t hour;          // 0-23 — the moment FULL BRIGHTNESS is reached,
  uint8_t minute;        //        not the moment the ramp starts
  uint8_t weekdayMask;   // which days this alarm fires on; bit 0 = Monday
  uint16_t rampMinutes;  // how long before `hour:minute` the ramp begins
  uint16_t holdMinutes;  // how long full brightness is held afterwards
  bool enabled;
};

enum class Phase : uint8_t {
  Idle,
  Ramping,
  Holding,
};

struct State {
  Phase phase;
  float progress;  // 0..1 while Ramping; 1 while Holding; 0 when Idle
};

// The span of time one alarm occurrence occupies, in absolute local seconds.
struct Window {
  uint32_t rampStart;
  uint32_t full;  // the configured alarm time
  uint32_t end;   // full + hold
};

// Monday = 0. `day` is days since the Unix epoch in local time.
[[nodiscard]] constexpr uint8_t weekdayOf(uint32_t day) {
  return static_cast<uint8_t>((day + 3u) % 7u);
}

// Everything the alarm table amounts to at one instant.
struct Activity {
  bool any = false;
  State state{Phase::Idle, 0.0f};
  uint32_t latestEnd = 0u;  // latest end among the occurrences active now
};

// Alarm occurrences may overlap, and when they do the **brightest wins**:
// `state` is the furthest-along of them. That keeps output monotonic through
// a cluster of alarms — without it, a second alarm opening its window would
// hijack the lamp at whatever progress it happened to be at, dropping a
// half-finished sunrise back to darkness.
//
// `latestEnd` is what cancellation needs: stopping only one occurrence lets a
// sibling switch the lamp back on moments later.
[[nodiscard]] Activity activityAt(uint32_t nowLocal,
                                  std::span<const Alarm> alarms);

class Session {
 public:
  // `nowLocal` is seconds since the Unix epoch, already shifted to local time.
  // Call this often; it is a pure function of the clock plus the cancellation
  // and manual-run state held here.
  [[nodiscard]] State update(uint32_t nowLocal, std::span<const Alarm> alarms);

  // Stop everything running now — every overlapping occurrence and any manual
  // run, not just one of them. Affects only what is in progress; tomorrow's
  // alarm is untouched, and there is no disabled state to get stuck in. Does
  // nothing when the lamp is already idle.
  void cancel(uint32_t nowLocal, std::span<const Alarm> alarms);

  // Begin a ramp immediately, independent of any alarm. Takes precedence over
  // an alarm occurrence while it runs.
  void startManual(uint32_t nowLocal, uint16_t rampMinutes,
                   uint16_t holdMinutes);

  [[nodiscard]] bool manualRunning() const { return manual_.has_value(); }

 private:
  // A reboot cancels whatever was running. The lamp cannot be trusted to know
  // the time immediately after a power cut — no battery-backed RTC, and NTP
  // needs a router that shared the outage — so rather than resume into a
  // half-finished ramp on a possibly wrong clock, the first update suppresses
  // any occurrence already under way. See TODO-RK-005.
  bool firstUpdateDone_ = false;

  // Stay dark until this moment. Set from Activity::latestEnd, so a cancel
  // covers every occurrence that was running — and expires on its own, which
  // is what keeps "cancel today" from touching tomorrow.
  std::optional<uint32_t> suppressUntil_;
  std::optional<Window> manual_;
};

}  // namespace schedule
