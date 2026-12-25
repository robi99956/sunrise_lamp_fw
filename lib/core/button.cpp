#include "button.h"

namespace button {

namespace {

constexpr uint8_t asBits(Context c) { return static_cast<uint8_t>(c); }

}  // namespace

Action actionFor(std::span<const Binding> bindings, const Gesture& gesture,
                 Context current) {
  for (const Binding& binding : bindings) {
    if (binding.clicks != gesture.clicks) {
      continue;
    }
    if (binding.lastWasLong != gesture.lastWasLong) {
      continue;
    }
    if ((asBits(binding.context) & asBits(current)) == 0u) {
      continue;
    }
    return binding.action;
  }
  return Action::None;
}

void Recognizer::reset() {
  clicks_ = 0u;
  lastWasLong_ = false;
}

std::optional<Gesture> Recognizer::update(bool pressed, uint32_t nowMs) {
  if (pressed != rawState_) {
    rawState_ = pressed;
    rawChangedAt_ = nowMs;
  }

  const bool settled = (nowMs - rawChangedAt_) >= config_.debounceMs;
  if (settled && stableState_ != rawState_) {
    stableState_ = rawState_;
    if (stableState_) {
      pressStartedAt_ = nowMs;
    } else {
      lastWasLong_ = (nowMs - pressStartedAt_) >= config_.longPressMs;
      if (clicks_ < kMaxClicks) {
        clicks_ = static_cast<uint8_t>(clicks_ + 1u);
      }
      releasedAt_ = nowMs;
    }
  }

  // A gesture ends when the button has been up for longer than the gap that
  // would have joined another click to it. Holding the button therefore emits
  // nothing until release, which is the agreed behaviour: actions fire on
  // release, never part-way through a hold.
  const bool waitingForMoreClicks = (nowMs - releasedAt_) < config_.maxGapMs;
  if (clicks_ > 0u && !stableState_ && !waitingForMoreClicks) {
    const Gesture gesture{clicks_, lastWasLong_};
    reset();
    return gesture;
  }

  return std::nullopt;
}

}  // namespace button
