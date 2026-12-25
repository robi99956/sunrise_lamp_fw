# Sunrise lamp

A sunrise-simulating wake-up lamp built from parts: a 5-channel COB LED strip (RGB + warm white +
cool white) mounted over the head of a bed, driven by an ESP32-C3, with multiple alarms and weekday
gating configured from a phone over Bluetooth LE.

The point is not "a light on a timer". It is a light that starts from a glow faint enough not to
wake anyone, and climbs over half an hour through amber and warm white to daylight — which turns
out to be a problem about the *bottom* of the dimming curve, not the top.

## The other half of the experiment

**All firmware here is written by the machine spirit — 100% machine-made, no human-written code.**

That is the second point of this project. The lamp is a real thing that has to work over a real
bed, but it is also a test of whether an agent can carry a piece of embedded work from "I own a LED
strip" to a thing that wakes someone up, with the human acting as hands, senses and judgement
rather than as a programmer.

So the division of labour is strict, and it runs in one direction only:

| The machine spirit | Robert |
|---|---|
| Writes every line of firmware | Writes none |
| Designs the circuit and chooses parts | Buys, etches, wires, mounts |
| Reasons about what the hardware should do | Flashes, powers, measures, and says what it **actually** did |
| Can verify a build or a host-side test | Verifies everything physical |

The consequence worth stating plainly: **nothing in this repository is verified until Robert
reports what the hardware did.** A clean compile is not evidence that a lamp works. Where a
document states a number that was calculated rather than measured, it says so.

The [agent/](agent/) directory exists because of this arrangement — it is the operating manual the
machine spirit works from, and the record of what it has been told.

## Status

| Part | State |
|---|---|
| Requirements | Agreed — see [docs/requirements.md](docs/requirements.md) |
| Platform choice | Arduino-ESP32, with Matter left possible later |
| Power stage | Designed — see [docs/power-stage.md](docs/power-stage.md) |
| Parts | Specified, not yet bought |
| Firmware | Not started |
| Phone app | Last step, not designed |

## Hardware at a glance

- COB RGB+CCT strip, 24 V, 20 W/m, 840 LED/m, Ra > 90, common anode — 1.4 m, with room for a second
- ESP32-C3 (LOLIN C3 Mini form factor), five LEDC PWM channels driving low-side MOSFETs
- External sealed 24 V supply; nothing above 24 V DC exists inside the build
- Two bedside buttons, wire-OR'd onto one input

## Repository layout

```
CLAUDE.md     instructions for the coding agent — start here if you are one
docs/         human-facing documentation
TODO.md       known problems, with stable ids
agent/        agent-facing routing, conventions, vocabulary and procedures
```

`docs/CLAUDE_PROJECT_KICKSTART.md` is an **archive**: the generic template the `agent/` structure
was built from, kept for provenance. It is not instructions and does not describe this project.

## Safety note

This is a low-voltage project by deliberate choice. Mains stays inside a moulded, externally
certified power brick and never enters anything built here. If a change would alter that, it is a
decision to be made explicitly, not a detail.

## License

MIT — see [LICENSE](LICENSE).
