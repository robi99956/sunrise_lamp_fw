# Conventions

**Sync marker:** 2026-12-26, commit 33538a6 plus uncommitted changes to this file.

Everything here is now followed by real code rather than proposed for it. Two caveats worth
keeping in mind:

- **The error-handling rules are barely exercised.** There is very little error handling yet, so
  those rules are intent more than practice.
- **None of this has run on hardware.** These are rules about source code; what the lamp does is
  a separate question entirely, and the answer to it comes from Robert, not from a clean build.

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

## Naming

| Kind | Convention |
|---|---|
| Files | `snake_case.cpp` / `snake_case.h` |
| Types | `PascalCase` |
| Functions and methods | `camelCase` |
| Local variables | `camelCase` |
| Constants | `kPascalCase` |
| Private members | trailing underscore — `brightness_` |
| Macros | `UPPER_SNAKE` — avoid; prefer `constexpr` |

**Why `k` on constants.** Without it, constants and types are spelled the same way, appear in the
same positions, and neither is declared near its use — so `DutyMax` reads like a type at a glance
where `kDutyMax` cannot. The prefix is otherwise arbitrary (it is Google's convention, `k` for
*konstant*), and it was kept for that one reason.

`UPPER_SNAKE` would be the traditional alternative, but it is reserved here for macros. Reusing it
for constants would blur the distinction that actually matters: macros ignore scope and type, and
`src/credentials.h` is the only file permitted to have any.

## The C++ subset

C++ offers several incompatible ways to write the same program. This project picks one and sticks
to it, so that code written months apart still reads as one thing.

The rules are not borrowed wholesale from MISRA C++:2023 or AUTOSAR C++14 — those exist to satisfy
a certification auditor who does not exist here. What *is* borrowed is their reasoning, wherever it
survives translation to this project's actual failure mode: **the lamp runs unattended for months,
over a bed, and must not fail at 3 a.m.**

### Banned

| | Rule | Why |
|---|---|---|
| B1 | **No heap allocation after `setup()` returns.** No `new`/`delete`, no container that grows at runtime. | Fragmentation over months of uptime. An allocation that fails at 3 a.m. is a lamp that does not wake you, and it will fail on the night it has been up longest. |
| B2 | **No Arduino `String`.** Fixed `char` buffers or `std::string_view`. | Concatenation allocates and reallocates. It is the single most common cause of ESP32 heap fragmentation. |
| B3 | **No `throw`, no `catch`.** Compiler-enforced by `-fno-exceptions`. | An exception path is an untested path, and nothing here can meaningfully recover by unwinding. |
| B4 | **No RTTI** — `dynamic_cast`, `typeid`. Compiler-enforced by `-fno-rtti`. | Already off in the core build; relying on it would not link. |
| B5 | **No `<iostream>`, `<regex>`, `<thread>`, `std::function`.** | Code size, heap, or both. `std::function` allocates for any non-trivial capture. |
| B6 | **No non-trivial objects at namespace scope.** Use `constexpr`/POD globals, or function-local statics. | Static initialisation order across translation units is unspecified. That bug is found exactly once, in the dark. |
| B7 | **No macros where `constexpr`, `inline` or `enum class` works.** | Macros ignore scope and type. |
| B8 | **No C-style casts, no `using namespace` at file scope in a header.** | |

### Constrained

*Lettered `L` for "limited" — `C` is taken by the requirement ids in
[../docs/requirements.md](../docs/requirements.md).*

| | Rule |
|---|---|
| L1 | **Virtual functions and inheritance only once there are two real implementations.** Default to free functions and plain structs. This is working rule 9 applied to types. |
| L2 | **Templates for simple generics only.** No SFINAE, no recursive metaprogramming, no expression templates. If a template needs a comment explaining how it instantiates, it is too clever for this project. |
| L3 | **`auto` where the type is obvious from the right-hand side or unutterable** (lambdas, iterators). Not where it hides something the reader needs to see. |
| L4 | **Floating point is allowed, but the ESP32-C3 has no FPU** — every operation is a software library call. Fine at ramp rates (tens of hertz). **Never in an interrupt handler.** If a hot path appears, measure before converting anything to fixed point. |
| L5 | **Heap allocation during `setup()` is permitted.** The Wi-Fi and BLE stacks allocate internally no matter what we do, so a total ban would be a fiction rather than a rule. |

### Encouraged

- `constexpr` for anything computable at compile time; `constexpr` tables over runtime computation
- `enum class` over plain `enum`
- `[[nodiscard]]` on anything returning a status
- `std::array`, `std::span`, `std::optional`, `std::string_view` — all heap-free
- Designated initialisers, structured bindings, range-`for`

### What actually enforces this

| Rule | Enforced by |
|---|---|
| B3, B4 | The compiler — `-fno-exceptions`, `-fno-rtti` |
| **B8 (no C-style casts)** | The compiler — `-Wold-style-cast` with `-Werror` |
| L4 (float cost, no FPU) | Partly — `-Wdouble-promotion` catches accidental promotion to `double` |
| Narrowing, shadowing, sign mistakes, fallthrough, dead branches | The compiler — see the warning set below |
| **Everything else** | **Reading the code. Nothing else.** |

That last row is still the important one. This project has no static analysis (CD1,
TODO-RK-004) and no human writes or reviews the firmware, so for most of these rules the only
check that exists is an agent choosing to follow them.

## Warnings and `-Werror`

Our code compiles with **30 warning flags and `-Werror`**. Nothing in the candidate set had to be
dropped as unworkable — the full list lives in the `[strict]` section of
[../platformio.ini](../platformio.ini) and is mirrored in
[../lib/core/library.json](../lib/core/library.json).

This is not decoration. On the commit that introduced it, `-Wconversion` immediately found four
silent narrowing conversions in twelve lines of existing scaffold — code that had already built
successfully twice.

### The scoping rule

**`-Werror` must never reach third-party code.** The Arduino core is compiled from source by
PlatformIO (62 files) and warns freely; Unity fails `-Wsign-conversion` and `-Wfloat-equal`
immediately. PlatformIO has no single setting meaning "my code", so the strict set is applied in
two places:

| Our code | Applied via |
|---|---|
| `src/` | `build_src_flags` in `platformio.ini` |
| `lib/core/` | `build.flags` in `lib/core/library.json` |

The two lists are duplicated. **Keep them in step** — there is no mechanism that checks.

`build_flags` carries only `-fno-exceptions`, which is safe for the core (verified by a clean
rebuild of all 62 files). Test sources build at `-Wall -Wextra` only, because Unity is compiled
alongside them.

### Never include `<Arduino.h>` directly

Include [../src/arduino_quiet.h](../src/arduino_quiet.h) instead.

PlatformIO puts framework headers on the include path with `-I` rather than `-isystem`, so the
compiler does not treat them as third-party and they emit ~318 diagnostics under this warning set.
That header applies `#pragma GCC system_header`, which makes the compiler treat it and everything
it includes as a system header — their warnings suppressed, ours fully armed.

An earlier attempt listed individual warnings to ignore around the include. It needed extending
every time a flag was added, and could not suppress untagged preprocessor diagnostics such as
`#include_next is a GCC extension` at all. Do not go back to that.

## Error handling

- **Exceptions are not used** — see B3. Note that the Arduino core itself *is* built with
  `-fexceptions`; the ban applies to our code and is enforced on our translation units only.
- Functions that can fail return a status — `bool` where the only question is success, an enum
  where the caller must distinguish causes. Never signal failure through a sentinel value.
- IDF calls return `esp_err_t`. Check it. Do not discard it silently; if a failure is genuinely
  ignorable, say why in a comment.
- **Nothing aborts or reboots the device on a recoverable error.** A lamp that reboots mid-ramp at
  5 a.m. is worse than a lamp that logs and continues. Failure during hardware init at boot is the
  one place where refusing to continue may be correct — and the outputs must be off if it does.

## Why `lib/` and `src/` are separate

**This is a PlatformIO testing requirement, not an architectural preference.**

The `native` environment compiles for the host, so nothing including `<Arduino.h>` can build
there. `platformio.ini` sets `build_src_filter = -<*>` for `native`, which excludes `src/` from
the host build completely — so **anything in `src/` can never be unit-tested.** PlatformIO's
library finder compiles `lib/` for *both* environments, which makes it the only place testable
code can live.

So the split is "testable" versus "untestable", and the directory name is only where PlatformIO
happens to draw that line.

The alternative — `test_build_src = yes` with a per-file `build_src_filter` listing each pure
file — was considered and rejected: a new pure file would have to be added to that list by hand,
and forgetting would leave it silently untested. A directory rule needs no upkeep.

**There is exactly one library, `lib/core/`, and it should stay that way.** Each library needs its
own `library.json` carrying a copy of the 30-flag warning list (see below), so a second library
would mean a third copy of that list to keep in step. Domain boundaries live in **namespaces**,
not directories: the directory is a build artefact, the namespace is the meaning. `lib/core/` can
hold `namespace light` and a scheduling namespace side by side without confusion.

## Secrets

Wi-Fi credentials — and anything like them later — reach the build through **environment
variables**, never through a file in the repository.

```
credentials.env.example   placeholders, committed, documents the variable names
        ↓  copied outside the repo, filled in, sourced before building
platformio.ini            -DSUNRISE_WIFI_SSID='"${sysenv.SUNRISE_WIFI_SSID}"'
        ↓
src/credentials.h         credentials::kWifiSsid / kWifiPassword / kWifiConfigured
```

Three rules, in order of importance:

1. **The build must succeed when the variables are unset.** This is not politeness, it is what
   makes the project workable: the agent can never hold the credentials, and if a missing value
   were a hard error the agent could never compile or test its own work. Unset means
   `kWifiConfigured` is false and the lamp does not join a network. Do not "improve" this into an
   `#error`.
2. **`build_src_flags` only, never `build_flags`.** `lib/core` must stay compilable by the host
   tests, and a secret is hardware-side configuration. Nothing in `lib/` may ever need one.
3. **Macros live in `src/credentials.h` and nowhere else.** The preprocessor is the only way a
   build-time value can reach the source, so the macros are converted to `constexpr` on arrival
   and then `#undef`ed — see rule B7. No other file should mention `SUNRISE_WIFI_*`.

`.gitignore` covers `*.env` with a `!*.env.example` exception, plus `.devenv_exclude/`. A
filled-in copy left in the repo root cannot be committed by accident; keeping it outside the repo
is safer still.

## Testing

- **Ramp maths, gamma mapping, colour-temperature interpolation, alarm matching and weekday gating
  are all pure functions and belong in host-side unit tests** that run without hardware. This is
  the single highest-value testing decision available in this project — it is where the bugs will
  be, and it is testable on a laptop.
- **Pure logic goes in `lib/core/`**, for the reason above. `src/` holds only what cannot exist
  without hardware, and should stay thin.
- Hardware behaviour is verified by Robert on the bench, never by the agent, and never inferred
  from a passing build.
- Golden values for the ramp curve are pinned against the intended perceptual curve, not against
  whatever the code currently produces.

## Verification command block

The commands live in [../CLAUDE.md](../CLAUDE.md). Never add one there that has not actually been
run, and never report a verification result that was not actually produced.

## Getting PlatformIO

**`$HOME` does not survive a container rebuild. `/workspace` does.** Everything therefore installs
inside the repo, under `/workspace/.toolchain/` (gitignored). An earlier install under `~/.venvs`
and `~/.platformio` vanished between sessions, taking 5.3 GB of toolchain with it.

The container has no `pip`, no `ensurepip`, no `pipx` and no `sudo`, so the official
`get-platformio.py` installer **fails** — it cannot create its virtualenv. A venv is not
externally managed, so bootstrapping pip inside one works:

```sh
mkdir -p /workspace/.toolchain/tmp
python3 -m venv --without-pip /workspace/.toolchain/venv
curl -fsSL -o /workspace/.toolchain/tmp/get-pip.py https://bootstrap.pypa.io/get-pip.py
/workspace/.toolchain/venv/bin/python /workspace/.toolchain/tmp/get-pip.py
/workspace/.toolchain/venv/bin/pip install platformio
```

Then, for every session:

```sh
export PLATFORMIO_CORE_DIR=/workspace/.toolchain/platformio
export TMPDIR=/workspace/.toolchain/tmp
```

`PLATFORMIO_CORE_DIR` is what keeps the downloaded toolchain persistent — without it PlatformIO
defaults to `~/.platformio` and re-downloads everything after each rebuild.

**`TMPDIR` matters for a different reason: `/tmp` is mounted `noexec`.** esptool is a PyInstaller
bundle that unpacks and executes from the temp directory, so without it the build dies at
`bootloader.bin` with `failed to map segment from shared object` — an error that points nowhere
near its cause.

## Known deviations

Things the codebase violates on purpose, so a reviewer does not re-report them as new findings.

| | Deviation | Why |
|---|---|---|
| CD1 | **No static analysis.** `pio check` is not part of verification. | Bundled cppcheck 2.11 cannot parse GCC 14.2's `type_traits`: the `c3` environment fails outright, and `native` reports success in 0.03 s having analysed nothing. A green `native` result here is meaningless — do not add it back on seeing it pass. Tracked as TODO-RK-004. |

Hardware deviations are tracked separately, in the "Known deviations" section of
[../docs/power-stage.md](../docs/power-stage.md).
