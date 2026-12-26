# Sunrise lamp

Firmware and hardware design for a sunrise-simulating wake-up lamp: a 5-channel (RGB + warm white +
cool white) COB LED strip over a bed, driven by an ESP32-C3, with alarms configured from a phone
over BLE.

One-off personal project, single developer, no production deployment. Engineering shortcuts are
acceptable and expected — **except** where they touch the physical build or the lamp's behaviour
while someone is asleep. Those two exceptions are the whole reason the safety rules below exist.

**All firmware here is written by the agent — 100% machine-made, no human-written code.** That is
a deliberate condition of the project, not an accident of who had time. Robert is hands, senses and
judgement: he buys, etches, wires, mounts, flashes, powers and measures, and he reports what the
hardware actually did. He does not write firmware, and you should not ask him to.

Two things follow, and they are why rules 1 and 3 below are worded as strictly as they are. There
is no second pair of eyes on the code before it reaches a board — so a guess is not caught, it is
built. And the agent cannot observe the thing it is building — so **a clean compile is never
evidence that the lamp works.**

**Status:** hardware design settled, no firmware yet.

## Where to find things

Read [agent/index.md](agent/index.md) first — it is a routing table that says which document to
read for the situation you are in. Do not read every document on every task.

## Hard physical constraints

These are facts about the built object. They are not negotiable from inside a code change.

| | |
|---|---|
| Strip | COB RGB+CCT 5-in-1, 24 V, 20 W/m, 840 LED/m, Ra > 90, **common anode** |
| Length | 1.4 m per strip, **up to two strips** driven together from one set of channels |
| Worst-case load | 2.8 m × 20 W/m ≈ 56 W ≈ 2.4 A at 24 V; ~0.65 A per channel |
| MCU | ESP32-C3 (LOLIN C3 Mini form factor) — **6 LEDC channels, 5 used, one spare** |
| Supply | External sealed 24 V brick. **No mains anywhere inside this project.** |
| Switching | Low-side N-MOSFET per channel, gate pull-downs to ground |
| PWM | 2 kHz, 14-bit; practical duty floor ≈ 0.1% set by switching time, not resolution |

## Working rules

These apply to every session regardless of what is being worked on.

1. **Never guess.** If behaviour, a part's specification, an external contract, or developer intent
   is unclear, ask. A wrong guess here becomes an etched board or a lamp that fails at 3 a.m.
2. **Version control is read-only for the agent.** Read status, log and diffs freely. Never commit,
   push, stash, reset, or rewrite history — Robert does all of that.
3. **The agent never touches hardware.** No flashing, wiring, powering, or measuring. The agent
   writes code and designs; Robert builds and observes. **Nothing is verified until Robert reports
   what the hardware actually did** — a clean build is not evidence that the lamp works.
4. **Mains is out of scope.** If a design would introduce anything above 24 V DC into the build,
   stop and say so rather than designing around it. See [docs/power-stage.md](docs/power-stage.md).
5. **Outputs must be off by default.** Never write firmware that leaves an LED channel driven
   during boot, reset, or a fault path. The hardware pull-downs make off the default; firmware must
   not undo that. This lamp hangs over a bed.
6. **Strapping pins stay free.** GPIO2, GPIO8 and GPIO9 carry no load. GPIO18/19 are USB,
   GPIO20/21 are the debug UART. See the GPIO table in [docs/power-stage.md](docs/power-stage.md).
7. **Agree before anything expensive or repeatable.** Full builds, long scans, bulk web research —
   ask first, and don't re-run on your own initiative "just to check".
8. **Documentation is updated at the end of a task, with explicit permission** — never as you go.
9. **Smallest mechanism that solves the task.** No abstraction with one implementation, no layer
   nothing uses yet, nothing built "for later". Delete dead code rather than commenting it out.
10. **Comments earn their place** by saying what the code cannot — a datasheet constraint, a
    non-obvious decision, a workaround. Anything derivable from the file itself should be deleted.
11. **C++ here is a subset, not the whole language.** Read "The C++ subset" in
    [agent/conventions.md](agent/conventions.md) before writing any code. Two of its rules are
    compiler-enforced (no exceptions, no RTTI); the rest hold only because you follow them — there
    is no static analysis and no human reviews this firmware.

## Question labelling

So replies can be terse: **questions get letters**, **options within a question get roman
numerals**, everything else gets numbers. Keep the big picture in the chat message; depth goes in a
plan or a design doc. One topic per message.

## Verification

Run from the repository root. **Every command here has actually been run and passed** — last
confirmed 2026-12-23. Never add one that has not.

```sh
export PLATFORMIO_CORE_DIR=/workspace/.toolchain/platformio
export TMPDIR=/workspace/.toolchain/tmp
PIO=/workspace/.toolchain/venv/bin/pio

$PIO test -e native   # host-side unit tests (19 passing)
$PIO run -e c3        # compile firmware (292836 B flash, 22.3%; 4.5% RAM)
```

**Both environment variables are required, for different reasons.**

`PLATFORMIO_CORE_DIR` keeps PlatformIO's packages inside the repo. `$HOME` does **not** survive a
container rebuild and `/workspace` does — without this, the 5.3 GB toolchain is re-downloaded
every session. `/workspace/.toolchain/` is gitignored.

`TMPDIR` is needed because `/tmp` is mounted `noexec` and esptool is a PyInstaller bundle that
unpacks and executes from the temp directory. Without it the build fails at `bootloader.bin` with
a misleading `failed to map segment from shared object`.

If `pio` is missing entirely, the container was rebuilt — see "Getting PlatformIO" in
[agent/conventions.md](agent/conventions.md).

**Robert only.** No serial device exists inside the container, and the agent never flashes:

```sh
$PIO run -e c3 -t upload
$PIO device monitor
```

**`pio check` does not work and is deliberately absent.** Bundled cppcheck 2.11 cannot parse GCC
14.2's `type_traits`, so the `c3` environment fails outright; the `native` environment reports
success in 0.03 s having analysed nothing. Neither result means anything — do not put either in
this block.

## Module map

| Unit | Owns |
|---|---|
| `lib/core/duty.*` | Brightness-to-duty maths: gamma, the duty floor, LEDC resolution. |
| `lib/core/ramp.*` | The sunrise colour path — keyframes and interpolation. Knows nothing about time. |
| `lib/core/button.*` | Gesture recognition and the gesture→action table. Knows nothing about GPIO. |
| `lib/core/schedule.*` | Clock + alarm table → phase and ramp progress. Knows nothing about RTC, NTP or NVS. |
| `lib/core/` | **No Arduino headers anywhere in here.** This is what the host tests compile. |
| `lib/core/library.json` | The strict warning set for the library — duplicated from `platformio.ini`'s `[strict]`. Keep the two in step. |
| `src/main.cpp` | Arduino glue: GPIO setup, LEDC attach. Currently initialises all five channels off and nothing else. |
| `src/arduino_quiet.h` | The only place `<Arduino.h>` is included. **Never include it directly** — see `agent/conventions.md`. |
| `src/credentials.h` | Wi-Fi credentials from build-time environment variables. The only file allowed to use macros. Builds fine when they are unset. |
| `test/test_*/` | Host-side tests for `lib/core`, run by the `native` environment. One directory per unit. |

**The rule that makes this worth having:** anything that is pure computation — ramp curves, colour
temperature mixing, alarm matching, weekday gating — goes in `lib/`, never in `src/`. `src/` holds
only what cannot exist without hardware, and should stay thin. The `native` environment is the
agent's *only* real verification, and it can see nothing outside `lib/`.

A new file inside an existing unit that follows the naming convention does not need an entry here.
