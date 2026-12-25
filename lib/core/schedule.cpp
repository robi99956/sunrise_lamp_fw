#include "schedule.h"

namespace schedule {

namespace {

constexpr State kIdle{Phase::Idle, 0.0f};

// Where `now` sits inside a window. Callers must only pass a window that
// contains `now`.
State stateWithin(const Window& window, uint32_t now) {
  if (now >= window.full) {
    return State{Phase::Holding, 1.0f};
  }
  const uint32_t span = window.full - window.rampStart;
  if (span == 0u) {
    // A zero-length ramp has no position to report; treat it as already there
    // rather than dividing by zero.
    return State{Phase::Holding, 1.0f};
  }
  const float elapsed = static_cast<float>(now - window.rampStart);
  return State{Phase::Ramping, elapsed / static_cast<float>(span)};
}

std::optional<Window> windowFor(const Alarm& alarm, uint32_t day,
                                uint32_t now) {
  if (!alarm.enabled) {
    return std::nullopt;
  }
  const uint8_t weekdayBit = static_cast<uint8_t>(1u << weekdayOf(day));
  if ((alarm.weekdayMask & weekdayBit) == 0u) {
    return std::nullopt;
  }

  const uint32_t full = day * kSecondsPerDay +
                        static_cast<uint32_t>(alarm.hour) * 3600u +
                        static_cast<uint32_t>(alarm.minute) * 60u;
  const uint32_t rampSeconds = static_cast<uint32_t>(alarm.rampMinutes) * 60u;
  // Guards the epoch edge; also means a ramp cannot wrap around to the end of
  // time if someone configures something absurd.
  const uint32_t rampStart = rampSeconds > full ? 0u : full - rampSeconds;
  const uint32_t end = full + static_cast<uint32_t>(alarm.holdMinutes) * 60u;

  if (now < rampStart || now >= end) {
    return std::nullopt;
  }
  return Window{rampStart, full, end};
}

}  // namespace

std::optional<Window> activeWindow(uint32_t nowLocal,
                                   std::span<const Alarm> alarms) {
  const uint32_t today = nowLocal / kSecondsPerDay;

  // Three candidate days, because a window can straddle midnight in either
  // direction, and the weekday mask always refers to the day the alarm goes
  // off — not the day its ramp begins or its hold ends:
  //   tomorrow  — an alarm at 00:15 with a 30 min ramp starts at 23:45 today
  //   today     — the ordinary case
  //   yesterday — an alarm at 23:50 with a 30 min hold ends at 00:20 today
  for (const Alarm& alarm : alarms) {
    for (uint32_t offset = 0u; offset < 3u; ++offset) {
      if (today + 1u < offset) {
        continue;  // guards the epoch edge
      }
      const uint32_t day = today + 1u - offset;
      if (const std::optional<Window> window = windowFor(alarm, day, nowLocal);
          window.has_value()) {
        return window;
      }
    }
  }
  return std::nullopt;
}

void Session::startManual(uint32_t nowLocal, uint16_t rampMinutes,
                          uint16_t holdMinutes) {
  const uint32_t full =
      nowLocal + static_cast<uint32_t>(rampMinutes) * 60u;
  manual_ = Window{nowLocal, full,
                   full + static_cast<uint32_t>(holdMinutes) * 60u};
}

void Session::cancel(uint32_t nowLocal, std::span<const Alarm> alarms) {
  if (manual_.has_value() && nowLocal < manual_->end) {
    manual_.reset();
    return;
  }
  if (const std::optional<Window> window = activeWindow(nowLocal, alarms);
      window.has_value()) {
    cancelledEnd_ = window->end;
  }
}

State Session::update(uint32_t nowLocal, std::span<const Alarm> alarms) {
  if (manual_.has_value()) {
    if (nowLocal >= manual_->end) {
      manual_.reset();
    } else if (nowLocal >= manual_->rampStart) {
      return stateWithin(*manual_, nowLocal);
    }
  }

  const std::optional<Window> window = activeWindow(nowLocal, alarms);

  if (!firstUpdateDone_) {
    firstUpdateDone_ = true;
    if (window.has_value()) {
      cancelledEnd_ = window->end;
    }
  }

  if (!window.has_value()) {
    return kIdle;
  }
  if (cancelledEnd_.has_value() && *cancelledEnd_ == window->end) {
    return kIdle;
  }
  return stateWithin(*window, nowLocal);
}

}  // namespace schedule
