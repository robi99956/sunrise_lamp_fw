# Requirements

**Sync marker:** 2026-12-22, working tree (no commits yet).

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

## Decisions and their reasons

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

## Open questions

| | Question | Blocks |
|---|---|---|
| Q1 | Confirm 20 W/m from the reel or listing. The figure is the class standard and the listing matches the class, but the specific product page could not be read (Allegro returns 403 to automated fetches). | Supply sizing — already has margin, so low risk |
| Q2 | Confirm the board is genuinely an ESP32-C3. AliExpress listed it as such; Robert will buy a real C3 if it is not. | Nothing — design is unconditionally for C3 |
| Q3 | Phone app: platform, and who writes it. Agreed as the last step of the project. | BLE protocol design, eventually |
