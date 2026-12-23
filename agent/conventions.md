# Conventions

**Sync marker:** 2026-12-23, commit 45aff1e plus uncommitted changes to this file.

**Most of this file is provisional.** No firmware exists, so nothing below has been exercised by
real code. Anything marked *(unverified)* must be confirmed before it is treated as settled.

## Language and toolchain

- **Arduino-ESP32** targeting ESP32-C3. C++17 *(unverified — depends on the Arduino core version
  that ends up installed)*.
- The IDF `ledc` driver is available directly underneath Arduino and **should be used for the PWM
  layer** rather than the Arduino wrapper, because the duty floor depends on exact control of
  frequency and resolution. See [../docs/power-stage.md](../docs/power-stage.md).
- **PlatformIO Core, pinned to `platform-espressif32 @ ^8.0.0`** (Arduino core 3.3.x). Settled
  2026-12-23; see TODO-RK-001 and the decision note in
  [../docs/requirements.md](../docs/requirements.md).
  - Do **not** use the `pioarduino` fork. It existed because the official platform was frozen on
    Arduino core 2.0.17 during a PlatformIO/Espressif dispute; that ended with official 8.0.0 in
    October 2026. Advice recommending pioarduino is now out of date.
  - Do **not** float to 9.x (Arduino core 4.0.0) without a reason. It is weeks old, it is a major
    core bump, and library compatibility — NimBLE-Arduino above all — is not yet settled. Nothing
    this project needs arrived in 4.0.
- **Every build step is a shell command.** Requirement C1: no IDE, no GUI, no editor plugin
  anywhere in build, flash, test or monitor. PlatformIO Core is a standalone CLI and satisfies
  this; the VS Code extension is not used.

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
