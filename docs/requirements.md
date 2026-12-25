# Requirements

**Sync marker:** 2026-12-25, commit d8fd308 plus uncommitted changes to this file.

What was agreed before any code existed, and why. This is the record of decisions — the reasoning
matters as much as the choice, because it is what tells a later reader whether a decision still
holds when something changes.

## What this is

A sunrise-simulating wake-up lamp, built from parts, mounted over the head of a bed. One-off
personal project for a single developer. Not a product, no production scale, no second user.

## Must have

| | Requirement |
|---|---|
| M1 | Scheduled sunrise ramp |
| M2 | Weekday gating (different behaviour on workdays and weekends) |
| M3 | Multiple independent alarms |
| M4 | Wall-clock time from NTP over Wi-Fi |
| M5 | Tunable colour temperature through the ramp — not brightness alone |
| M6 | Alarms configured from a phone over **Bluetooth LE**, with no cloud and no router dependency |
| M7 | Two physical buttons, one each side of the bed, wire-OR'd onto a single input |
| M8 | After reaching full brightness, hold for a **configurable** time, then turn off — abruptly, with no ramp down |
| M9 | **Manual cancel** at any point during a ramp or hold, from a bedside button or over BLE |
| M10 | Button gestures are **configurable, not hardcoded** — a table maps (click count, final-press length, lamp state) to an action |

## Nice to have

| | Requirement | Note |
|---|---|---|
| N1 | Google Home integration | Realistically **Matter over Wi-Fi**, not the Assistant SDK. The C3 supports it. Keep the light engine and the transport separate so this can be added without touching ramp code. |
| N2 | Sunset / wind-down ramp | Same engine run backwards; cheap once the ramp exists |
| N3 | Spectrum quality beyond tunable white | Largely free — the chosen strip is already Ra > 90 |

## Out of scope

- **Sound.** Explicitly deferred, not forgotten.
- **Mains.** Nothing above 24 V DC inside the build, by deliberate choice.
- **Any second installation.** No multi-device support, no provisioning flow for someone else.

## Development constraints

Constraints on how the project is built, as opposed to what the lamp does.

### C1 — Everything builds from the console

All software in this project — firmware now, the phone app later — must **build, flash, test and
be monitored from documented shell commands**. No step in any of those may require an IDE, a GUI,
or an editor plugin.

**Why, in order of weight:**

1. **The agent can only verify what it can run.** A build step that exists only as a button is a
   step the agent cannot reproduce, cannot check, and must take on trust. This project already has
   a large category of things the agent must take on trust — everything about the physical lamp —
   and there is no reason to add the build to it.
2. **The verification block in [../CLAUDE.md](../CLAUDE.md) is only meaningful if every command in
   it can actually be executed.** That block is forbidden from listing commands that have not been
   run; a GUI step makes the rule unenforceable.
3. **The command is the record.** A documented command line is reproducible a year later; a
   remembered sequence of clicks is not.

**What this does not mean:** Robert edits in whatever he likes. The constraint is on the build, not
on the editor.

**What it rules in and out:**

| | |
|---|---|
| Allowed | PlatformIO Core (`pio`) — the CLI installs standalone, with no VS Code involvement |
| Allowed | `arduino-cli` |
| Allowed | ESP-IDF `idf.py` |
| Excluded | Arduino IDE, and any workflow whose build or flash step is a GUI action |



### Build from parts, not adapt a product
A commercial smart bulb would have been far less work but caps what is achievable on spectrum and,
critically, on low-end dimming — which is the hard part of this specific problem.

### Low voltage only
An industrial screw-terminal supply was available but would have put bare 230 V terminals inside
the enclosure. An external sealed brick keeps mains inside a moulded, externally certified part and
costs about 80 PLN. The safety boundary was worth more than the saving.

### Two strips' worth of headroom, one strip possibly installed
There is physical space for two 1.4 m runs. Which gets mounted is undecided, so the supply, wiring
and switching are all sized for two. Buying a larger brick now is far cheaper than rebuying later.

### Both strips driven together
One set of five MOSFETs, both strips in parallel. Independent control of the two strips would need
five more channels, and the C3 has exactly one spare. The current is trivial either way.

### Arduino-ESP32 over ESPHome and ESP-IDF
The three defining pieces of this project — the dimming curve, a BLE protocol we own because we are
writing the client, and alarm state in NVS — must be written by hand on any platform.

ESPHome was the serious alternative and was rejected on two specific grounds, both verified rather
than assumed:
- Its light component applies gamma *after* the transition curve, and low-brightness smoothness is
  a known, actively reported weakness. Its default transition is 1 second; this project needs
  30–45 minutes across five channels. That is three orders of magnitude outside its design centre,
  in precisely the region where it is weakest.
- `on_time` scheduling is compile-time. Phone-set alarms would need the `datetime` component or an
  out-of-tree dynamic-on-time component.

Fixing both would mean writing custom C++ components inside ESPHome — ESP-IDF's difficulty plus a
YAML indirection layer. Arduino-ESP32 *is* ESP-IDF underneath, so the IDF `ledc` driver stays
directly available where precision matters, with no migration if more control is needed later.

**ESPHome would be the right answer if the custom phone app were dropped** and Home Assistant
became the interface. That is the condition to re-examine if the app stalls.

### MicroPython
Ruled out by the developer. Not revisited.

### Official PlatformIO platform, pinned to 8.x
*Settled 2026-12-23, closing TODO-RK-001.*

From late 2023 a commercial dispute between PlatformIO and Espressif froze the official
`platform-espressif32` on Arduino core 2.0.17, which is why the community `pioarduino` fork existed
and why most advice found online still recommends it. **That ended in October 2026** with official
8.0.0 (Arduino core 3.3.12). The fork is no longer needed, and anything recommending it should be
read as predating that date.

**8.x rather than 9.x** (Arduino core 4.0.0, released about a month ago): 4.0 is a major core bump
whose library ecosystem — NimBLE-Arduino in particular, which this project depends on for M6 — has
not settled, and nothing this project needs was added in it. Core 3.3.x has the stable `ledc` API
and broad library coverage. Pinned explicitly rather than floating, so a platform release cannot
silently change the toolchain under a lamp that is working.

Revisit when NimBLE-Arduino and the rest of the dependency set have known-good 4.x support, or if
something specific is needed from core 4.

### The alarm time is when the ramp *ends*
*Settled 2026-12-25.*

A configured alarm of 06:30 means **full brightness at 06:30**, so a 30-minute ramp begins in the
dark at 06:00. This matches how commercial wake-up lights behave and how people actually think
about an alarm.

The consequence for the data model: the stored alarm time and the ramp start time are different
numbers, and the scheduler must work backwards from the alarm by the ramp duration. A ramp whose
duration is changed moves its own start time without the alarm time changing.

### Ramp duration is per-alarm, not a constant
*Settled 2026-12-25.*

Costs a field in NVS and in the BLE protocol. Taken anyway because duration is precisely the
parameter that needs tuning after the first few mornings, and a fixed value cannot be learned
from.

### The ramp starts in deep amber, below what white LEDs can reach
*Settled 2026-12-25. Implemented in `lib/core/ramp.cpp`.*

Red leads, green follows to widen red into amber, warm white takes over past 2700 K, and cool
white joins only at the end. Below roughly 2700 K the white channels physically cannot go — this
is the entire reason the build uses a 5-in-1 strip rather than tunable white.

Blue is held at zero for the whole ramp: cool white already supplies the blue end of the spectrum,
and blue is the most melatonin-suppressing part of the visible range, so it has no place early in
a wake-up sequence. A host-side test asserts this, so changing it has to be deliberate.

The keyframe values are **intent, not measurement**, and are expected to move once the lamp exists.

### Button gestures are a lookup table, not a handler
*Settled 2026-12-25. Implemented in `lib/core/button.*`.*

Three knobs describe the button, and they are **global** — one set for the whole lamp, not per
binding: debounce, the threshold above which a press is "long", and the maximum release-to-press
gap inside one gesture. A binding then varies only by click count, whether the **final** press was
long, and which lamp state it applies in.

Classifying only the final press is what makes "click, click, hold" expressible without per-press
timing, and it keeps matching to three equality checks.

**Actions fire on release, never part-way through a hold.** Firing at the long-press threshold
would give better feedback in the dark, but there is no status LED yet to give that feedback with.
Revisit if one appears.

**`Active` means any moment part of the strip is lit** — the ramp and the hold that follows it,
not just the ramp. `Idle` is everything else. A binding can target either or both.

The action set is deliberately thin (`StartRamp`, `Cancel`, `None`): which functions should exist
is not decided, and the engine does not care.

### Cancel affects today only
*Settled 2026-12-25.*

Cancelling a ramp or hold stops the current occurrence and nothing else. Tomorrow's alarm is
untouched; there is no "disable until re-enabled" state to get stuck in.

### A reboot is treated as a cancel
*Settled 2026-12-25. Provisional — see TODO-RK-005.*

"Resume where it left off" was the original intent, but it cannot be done reliably: the ESP32-C3
has no battery-backed RTC, so after a power cut the lamp does not know the time until NTP
succeeds — which needs Wi-Fi, which needs a router that was on the same power cut.

Rather than build a partial resume, a reboot during a ramp or hold simply ends it. Robert will
see how often it actually happens before any effort goes into fixing it. TODO-RK-005 records what
fixing it would cost.

### Overlapping alarms: brightest wins
*Settled 2026-12-25. Implemented in `lib/core/schedule.cpp`.*

Alarms are allowed to overlap, and no validation prevents it. When two or more occurrences are
live at once, the lamp follows **whichever is furthest along**. The guarantee is that output is
never worse than any single active alarm would have given on its own.

The rejected alternative was resolving by table order, which is what the first implementation did
by accident. It was visibly wrong: a second window opening would seize the lamp at whatever
progress it happened to be at, collapsing a third-finished sunrise to darkness and snapping back
minutes later. Nothing in a phone UI makes "which alarm is first in the list" meaningful, so there
was no defensible way to keep it.

**Accepted consequence: output is not monotonic.** Brightest-wins picks the maximum at each
instant, and a window can *end* as well as begin — so a short alarm nested inside a long one steps
the lamp down when it finishes. Making output monotonic would need a latch, and a latch needs a
rule for when to release it, at which point the lamp no longer follows its own schedule. The
configuration required to see this is odd enough to live with. A test pins the behaviour so it is
not mistaken for a regression later.

### Cancel stops everything that is running
*Settled 2026-12-25.*

Cancel suppresses **every** live occurrence — all overlapping alarms and any manual run — until
the latest of their end times.

Stopping only the occurrence currently driving the lamp was the first implementation, and it
failed in the worst possible way: the lamp went dark, then switched itself back on minutes later
when a sibling alarm became the active one. A cancel that silently undoes itself at 6 a.m. is
worse than no cancel.

One edge follows from suppressing by time rather than by identity: a *different* alarm whose
window opens while the suppression is still running is also suppressed, if it ends before the
suppression point. That is deliberate — cancel means dark — but it is a choice, not a consequence.

## Open questions

| | Question | Blocks |
|---|---|---|
| Q1 | Confirm 20 W/m from the reel or listing. The figure is the class standard and the listing matches the class, but the specific product page could not be read (Allegro returns 403 to automated fetches). | Supply sizing — already has margin, so low risk |
| Q2 | Confirm the board is genuinely an ESP32-C3. AliExpress listed it as such; Robert will buy a real C3 if it is not. | Nothing — design is unconditionally for C3 |
| Q3 | Phone app: platform, and who writes it. Agreed as the last step of the project. | BLE protocol design, eventually |
