# Conventions

**Sync marker:** 2026-12-22, working tree (no commits yet).

**Most of this file is provisional.** No firmware exists, so nothing below has been exercised by
real code. Anything marked *(unverified)* must be confirmed before it is treated as settled.

## Language and toolchain

- **Arduino-ESP32** targeting ESP32-C3. C++17 *(unverified — depends on the Arduino core version
  that ends up installed)*.
- The IDF `ledc` driver is available directly underneath Arduino and **should be used for the PWM
  layer** rather than the Arduino wrapper, because the duty floor depends on exact control of
  frequency and resolution. See [../docs/power-stage.md](../docs/power-stage.md).
- **Build system undecided.** PlatformIO is the default assumption, but its ESP32 Arduino support
  has forked — the `pioarduino` fork tracks newer Arduino 3.x / IDF 5.x cores. **Verify the current
  state before scaffolding**; this is known friction for C3 boards, not a blocker.

## Naming *(provisional)*

| Kind | Convention |
|---|---|
| Files | `snake_case.cpp` / `snake_case.h` |
| Types | `PascalCase` |
| Functions and methods | `camelCase` |
| Local variables | `camelCase` |
| Constants | `kPascalCase` |
| Private members | trailing underscore — `brightness_` |
| Macros | `UPPER_SNAKE` — avoid; prefer `constexpr` |

## Error handling

- **No exceptions, no RTTI.** Standard for embedded Arduino-ESP32 builds.
- Functions that can fail return a status — `bool` where the only question is success, an enum
  where the caller must distinguish causes. Never signal failure through a sentinel value.
- IDF calls return `esp_err_t`. Check it. Do not discard it silently; if a failure is genuinely
  ignorable, say why in a comment.
- **Nothing aborts or reboots the device on a recoverable error.** A lamp that reboots mid-ramp at
  5 a.m. is worse than a lamp that logs and continues. Failure during hardware init at boot is the
  one place where refusing to continue may be correct — and the outputs must be off if it does.

## Testing

- **Ramp maths, gamma mapping, colour-temperature interpolation, alarm matching and weekday gating
  are all pure functions and belong in host-side unit tests** that run without hardware. This is
  the single highest-value testing decision available in this project — it is where the bugs will
  be, and it is testable on a laptop.
- Hardware behaviour is verified by Robert on the bench, never by the agent, and never inferred
  from a passing build.
- Golden values for the ramp curve are pinned against the intended perceptual curve, not against
  whatever the code currently produces.

## Verification command block

**Not yet real.** No commands have been run in this repository. This block gets filled in — with
commands that have actually been executed — when the firmware project is scaffolded.

Never report a verification result that was not actually produced.

## Known deviations

Things the codebase violates on purpose, so a reviewer does not re-report them as new findings.

*(None yet — no code.)*

Hardware deviations are tracked separately, in the "Known deviations" section of
[../docs/power-stage.md](../docs/power-stage.md).
