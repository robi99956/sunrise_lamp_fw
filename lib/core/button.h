#pragma once

#include <cstdint>
#include <optional>
#include <span>

// Button gesture recognition and the table that maps gestures to actions.
// Pure logic: it is told the button state and the current time, and knows
// nothing about GPIO, interrupts or what any action actually does.
//
// Both bedside buttons are wire-OR'd onto one input, so there is exactly one
// button here and no way to tell which side of the bed pressed it.

namespace button {

// Timing is global, not per-binding: one set of knobs describes how this
// button behaves, and bindings differ only in click count and whether the
// final press was held.
struct Config {
  uint32_t debounceMs;    // contact bounce ignored for this long after an edge
  uint32_t longPressMs;   // a press at least this long counts as "long"
  uint32_t maxGapMs;      // release->press gap allowed inside one gesture
};

inline constexpr Config kDefaultConfig{25u, 600u, 400u};

// Presses beyond this are not counted. Nothing sane binds to eight clicks;
// the cap exists so a stuck or chattering button cannot overflow the counter.
inline constexpr uint8_t kMaxClicks = 8u;

struct Gesture {
  uint8_t clicks;
  bool lastWasLong;  // only the final press is classified — see Binding
};

// What the lamp is doing when the gesture completes. Active means any moment
// when part of the strip is lit: the ramp itself and the hold that follows it.
// Values are bit flags so a binding can say "either".
enum class Context : uint8_t {
  Idle = 1u,
  Active = 2u,
  Any = 3u,
};

// Deliberately thin. Which functions exist is not decided yet; these two are
// the ones the lamp already needs.
enum class Action : uint8_t {
  None,
  StartRamp,
  Cancel,
};

// A gesture matches when the click count is equal, the final press matches
// `lastWasLong`, and the binding's context includes the current one. Only the
// last press is classified long or short, which is what makes "click, click,
// hold" expressible without per-press timing.
struct Binding {
  uint8_t clicks;
  bool lastWasLong;
  Context context;
  Action action;
};

// Returns the action for a completed gesture, or Action::None if the table
// has nothing for it. First match wins, so earlier entries take priority.
[[nodiscard]] Action actionFor(std::span<const Binding> bindings,
                               const Gesture& gesture, Context current);

class Recognizer {
 public:
  explicit Recognizer(const Config& config) : config_(config) {}

  // Feed the raw button state and the current millisecond count. Returns a
  // gesture on the update where one completes, nothing otherwise.
  //
  // `nowMs` may wrap — millis() does, every 49.7 days. All arithmetic here is
  // unsigned subtraction of recent timestamps, which stays correct across the
  // wrap. Do not rewrite these as signed comparisons.
  [[nodiscard]] std::optional<Gesture> update(bool pressed, uint32_t nowMs);

  // Abandon any gesture in progress.
  void reset();

 private:
  Config config_;
  bool rawState_ = false;
  bool stableState_ = false;
  bool lastWasLong_ = false;
  uint8_t clicks_ = 0u;
  uint32_t rawChangedAt_ = 0u;
  uint32_t pressStartedAt_ = 0u;
  uint32_t releasedAt_ = 0u;
};

}  // namespace button
