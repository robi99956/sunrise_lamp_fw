# Conventions

**Sync marker:** 2026-12-23, commit 9578368 plus uncommitted changes to this file.

**Parts of this file are still provisional** — only the toolchain and testing sections have been
exercised by real code. Anything marked *(provisional)* or *(unverified)* must be confirmed before
it is treated as settled.

## Language and toolchain

- **Arduino-ESP32** targeting ESP32-C3. **C++20** — confirmed from the toolchain, not assumed:
  Arduino core 3.3.12 on IDF 5.5.5 reports `__cplusplus=202002L`.
  - The `native` test environment is pinned to `-std=c++20` **to match**. If these ever diverge, a
    host test can pass on code the device rejects, which defeats the point of having host tests.
- **PWM may use either the Arduino `ledc*` API or the IDF `ledc` driver directly.** The reason for
  preferring IDF was exact control of frequency and resolution, and Arduino core 3.x's
  `ledcAttach(pin, freq, bits)` already gives both — so it is used in `src/main.cpp`. Reach for the
  IDF driver when something Arduino does not expose is actually needed (hardware fade, a specific
  timer assignment), not by default. See [../docs/power-stage.md](../docs/power-stage.md).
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

The commands live in [../CLAUDE.md](../CLAUDE.md). Never add one there that has not actually been
run, and never report a verification result that was not actually produced.

## Getting PlatformIO in this container

The container has no `pip`, no `ensurepip`, no `pipx` and no `sudo`, so the official
`get-platformio.py` installer **fails** — it cannot create its virtualenv. A venv is not
externally managed, so bootstrapping pip inside one works:

```sh
python3 -m venv --without-pip ~/.venvs/pio
curl -fsSL -o /tmp/get-pip.py https://bootstrap.pypa.io/get-pip.py
~/.venvs/pio/bin/python /tmp/get-pip.py
~/.venvs/pio/bin/pip install platformio
ln -sf ~/.venvs/pio/bin/pio ~/.local/bin/pio
```

**`/tmp` is mounted `noexec`.** esptool is a PyInstaller bundle that unpacks and executes from the
temp directory, so without `export TMPDIR="$HOME/.cache/tmp"` the build dies at `bootloader.bin`
with `failed to map segment from shared object` — an error that points nowhere near its cause.

## Known deviations

Things the codebase violates on purpose, so a reviewer does not re-report them as new findings.

| | Deviation | Why |
|---|---|---|
| CD1 | **No static analysis.** `pio check` is not part of verification. | Bundled cppcheck 2.11 cannot parse GCC 14.2's `type_traits`: the `c3` environment fails outright, and `native` reports success in 0.03 s having analysed nothing. A green `native` result here is meaningless — do not add it back on seeing it pass. Tracked as TODO-RK-004. |

Hardware deviations are tracked separately, in the "Known deviations" section of
[../docs/power-stage.md](../docs/power-stage.md).
