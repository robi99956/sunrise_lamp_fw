# Glossary

**Sync marker:** 2026-12-22, working tree (no commits yet).

This project mixes three vocabularies — photometry, LED hardware, and the ESP32 — and a term from
one is easy to misread as a term from another. Only terms where guessing from context would cause
an actual mistake are listed.

Terms marked **(external)** are owned by a specification, a datasheet, or a vendor. They are not
ours to redefine, and a local "fix" to their meaning is a bug.

## Lighting and photometry

**CCT — correlated colour temperature** *(external)*
How warm or cool a white looks, in kelvin. Low is warm/orange (2700 K), high is cool/blue
(6500 K). Counter-intuitively, *higher* kelvin looks *colder*. This project's strip spans
2700–6500 K using two separate white channels mixed against each other.

**CRI / Ra** *(external)*
How faithfully a light renders colour against a reference. Ra > 90 is good. The chosen strip is
Ra > 90, which is why the "spectrum quality" nice-to-have is largely already satisfied.

**Melanopic response**
The eye's non-visual, circadian-relevant sensitivity — peaks in blue, distinct from the brightness
the eye reports. It is why *when* blue enters the ramp matters, not just how much light there is.
Mentioned in the requirements as a nice-to-have; nothing in the design targets it yet.

**Ramp**
This project's term for a scheduled, gradual change in output over tens of minutes — the sunrise
itself. Distinct from a *transition*, which in most lighting frameworks means something closer to
one second.

**Duty floor**
This project's term for the lowest output the hardware can actually produce — set by MOSFET
switching time, **not** by PWM resolution. ≈0.1% at 2 kHz. The single most important number in the
design; see [../docs/power-stage.md](../docs/power-stage.md).

## LED hardware

**Common anode** *(external)*
The strip's wiring: one shared +24 V rail, with each colour channel switched to ground
independently. This is what forces low-side switching. The opposite arrangement (common cathode)
would require a different circuit entirely.

**Constant voltage strip** *(external)*
The strip has its own current-limiting resistors on board and is driven by applying 24 V, not by a
regulated current source. This is why two strips can simply be wired in parallel.

**Channel**
One of the five independently dimmable colours: R, G, B, WW (warm white), CW (cool white). "Five
channels" always means these, never ESP32 LEDC channels — which happen to also number five in use.
When ambiguity is possible, say "LEDC channel".

## ESP32-C3

**LEDC** *(external)*
Espressif's LED Control peripheral — the hardware PWM generator. On the C3 it provides **6
channels at up to 14-bit**, with frequency traded against resolution. Five are used; one is spare.

**Strapping pin** *(external)*
A GPIO whose level is sampled at reset to choose boot mode, then released. On the ESP32-C3 these
are **GPIO2, GPIO8, GPIO9** and nothing else. External circuitry holding one at the wrong level at
power-up is the most common cause of a board that will not boot.

**NVS — non-volatile storage** *(external)*
Espressif's key/value store in flash. Where alarm configuration will live, so it survives reboots.

**Matter** *(external)*
The smart-home interoperability standard, supported on the C3 over Wi-Fi. The realistic path to
the Google Home nice-to-have — not the Google Assistant SDK.

## Project terms

**Alarm**
A configured wake time with weekday gating. Multiple alarms exist independently. Settable from the
phone over BLE; stored in NVS.

**Wire-OR**
The two bedside buttons are wired in parallel onto a single GPIO, so either one triggers the same
input. The firmware cannot tell which side of the bed pressed it, and does not need to.
