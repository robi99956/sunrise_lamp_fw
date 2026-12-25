<!-- next id: 6 -->

# Problems

**Problems, not solutions.** What is wrong and what it costs. The fix is the planning stage's job
later, in [agent/plans/](agent/plans/).

Entries are written via [agent/skills/todo-entry.md](agent/skills/todo-entry.md), confirmed by
Robert before they are written. Ids are **never reused**, even after an entry is removed — the
counter at the top of this file only ever goes up.

Anything fixable at one line with no decision needed is an inline `// TODO`, not an entry here.

---

## TODO-RK-001 — Which Arduino-ESP32 toolchain to build against is undecided

**Status:** done — 2026-12-23. The fork ended: official `platform-espressif32` 8.0.0 shipped
Arduino core 3.x in October 2026, so the project pins `platform-espressif32 @ ^8.0.0` (core 3.3.x)
and pioarduino is not used.

Arduino-ESP32 was chosen as the platform, but PlatformIO's support for it has forked: the official
`platform-espressif32` and the community `pioarduino` fork track different Arduino core and ESP-IDF
versions. Which one to use has not been established, and neither has whether the chosen one
supports the ESP32-C3 cleanly at a current core version.

Nothing can be scaffolded until this is settled, so it blocks every firmware task. Choosing wrongly
is worse than choosing late — the C++ standard available, the `ledc` API shape, and whether IDF
5.x calls can be made directly all follow from it, and those assumptions are already written into
[agent/conventions.md](agent/conventions.md) as provisional.

## TODO-RK-002 — The duty floor is calculated, never measured

**Status:** open

The sunrise ramp is designed around a minimum usable duty cycle of roughly 0.1% at 2 kHz, derived
from an assumed MOSFET switching edge of 400–500 ns. No part of that has been measured — there is
no hardware yet, and the figure comes from datasheet-class reasoning rather than a scope trace.

If the real edge is closer to 2 µs, the floor is about five times higher and the sunrise begins at
a brightness that defeats the purpose of the lamp. The mitigations are known (lower the PWM
frequency, lower the gate resistor, start on the warm-white channel alone) but which is needed, and
whether they are sufficient, cannot be decided from a calculation. Until this is measured, every
statement about the bottom of the ramp is a prediction. Related: TODO-RK-003.

## TODO-RK-003 — MOSFET datasheet parameters are unconfirmed, and this blocks ordering

**Status:** open

The AOD4184A was selected on recalled figures for total gate charge, gate threshold voltage and
drain-source rating, not on a datasheet that was actually read. Gate charge is the parameter the
whole part choice rests on, because it sets the switching edge and therefore the duty floor
(TODO-RK-002) — conduction loss is irrelevant at 0.65 A.

The risk is buying five of the wrong part: one that is not fully enhanced at 3.3 V, or whose gate
charge is high enough to push the dimming floor somewhere unacceptable. Parts have not been
ordered yet, so the cost of resolving this now is nil and the cost of resolving it later is a
re-order and a second etch.

## TODO-RK-004 — The project has no working static analysis

**Status:** open

`pio check` cannot be used. The cppcheck bundled with PlatformIO is 2.11, which cannot parse GCC
14.2's `type_traits` header: checking the `c3` environment aborts with a syntax error inside the
toolchain's own standard library. Checking the `native` environment appears to pass, but completes
in 0.03 s having analysed essentially nothing — so it is a false green, which is worse than a
failure.

The cost is that the only automated checks on this codebase are the compiler's own warnings
(`-Wall -Wextra`) and the host-side unit tests. Nothing catches the class of defect a linter is
for — unused results, questionable casts, dead branches — and on a project where **no human writes
or reviews the firmware** (see `CLAUDE.md`), that is a larger gap than it would be elsewhere.
Recorded as a deviation in [agent/conventions.md](agent/conventions.md) as CD1.

## TODO-RK-005 — A power cut during a ramp cannot be recovered from

**Status:** open

The lamp has no way to know the time after losing power. The ESP32-C3 has no battery-backed RTC,
so wall-clock time comes from NTP, which needs Wi-Fi, which needs a router that was on the same
power cut. A cut at 06:15 with the alarm at 06:30 therefore produces a device that boots blind and
stays dark.

The agreed behaviour for now is to treat any reboot as a cancel (see the decision note in
[docs/requirements.md](docs/requirements.md)). That is honest but it means a brief outage in the
half hour before waking costs the alarm entirely, silently, with no indication until too late.
Robert will see how often this actually happens before anything is built.

Worth knowing before that decision is revisited: a DS3231 RTC module is roughly 10–15 PLN and
would make time survive power loss outright, also removing the dependency on NTP for ordinary
operation. It needs two GPIOs for I2C, and **GPIO6 and GPIO7 are the only pins left** — GPIO7
currently being the intended status LED. So fixing this spends the last of the pin budget, and
that trade is the real decision, not the price of the part. See the GPIO table in
[docs/power-stage.md](docs/power-stage.md).

A plain watchdog reset or brownout that does not take the router down is a different and much
easier case: the C3 reboots in under a second with NTP still reachable. Only the whole-room outage
is unrecoverable.
