# Power stage design

**Sync marker:** 2026-12-22, working tree (no commits yet). Not yet built or measured — every
number here is calculated, none is from a bench.

## Topology

The strip is **common anode**: one shared +24 V rail, five channels returning to ground. That
forces low-side switching — high-side would need five gate drivers referenced above the rail for
no benefit.

```
        +24V ──┬──────────────────────────► strip common anode (+V)
               │
          [1000µF/35V]
               │
              GND

   strip channel (R / G / B / WW / CW) ──────┐
                                             │ D
        GPIO ──[100Ω]──┬──────────────────── G   AOD4184A
                       │                     │ S
                    [10kΩ]                   │
                       │                     │
                      GND ───────────────────┴── power GND
```

Five identical channels. Both strips are wired in parallel onto the same five channels.

## GPIO assignment

The ESP32-C3 has exactly three strapping pins — GPIO2, GPIO8, GPIO9 — per
[Espressif's documentation](https://espressif.github.io/esp32-c3-book-en/chapter_5/5.2/5.2.6.html).
Several third-party pinout aggregators wrongly list GPIO4–7 as strapping pins; they are not.

| Function | GPIO | Why |
|---|---|---|
| PWM — Red | 0 | No boot involvement |
| PWM — Green | 1 | No boot involvement |
| PWM — Blue | 3 | No boot involvement |
| PWM — Warm white | 4 | Not a strapping pin |
| PWM — Cool white | 5 | Not a strapping pin |
| Buttons (both, wire-OR) | 10 | No boot involvement, internal pull-up available |
| *keep free* | 2, 8, 9 | Strapping — a load here risks a board that will not boot |
| *keep free* | 18, 19 | Native USB (flashing, serial) |
| *keep free* | 20, 21 | UART0 — reserved for debug output |
| *spare* | 6, 7 | GPIO7 drives the onboard LED; useful as a status indicator |

Five PWM channels against the C3's six LEDC channels. **One spare, and that is the entire budget.**
A sixth output means a different chip, not a firmware change.

## PWM: 2 kHz at 14-bit

LEDC on the C3 caps at 14-bit, with frequency traded against resolution (f × 2^N ≤ 80 MHz). At
2 kHz, 14-bit consumes 32.7 MHz of that budget — comfortable.

**Resolution is not the limit on the sunrise.** One LSB at 2 kHz is 30 ns, and no gate driven from
a C3 pin reproduces that. The binding constraint is the switching edge:

| Limit | Value at 2 kHz |
|---|---|
| Period | 500 µs |
| One LSB (14-bit) | 0.006% |
| Realistic minimum pulse (~400–500 ns, AOD4184A through 100 Ω) | **≈ 0.1%** |

So the hardware floor is about **0.1% of full output** — roughly sixteen LEDC counts, not one.

Two consequences the firmware must respect:

- **Start the ramp on the warm-white channel alone.** WW is roughly a quarter of total output, so
  0.1% of WW is about 0.03% of the lamp — a genuine faint glow rather than a visible "on".
- **If the bottom is still too bright, drop PWM to 1 kHz before touching the gate resistor.** That
  halves the floor for free, and 1 kHz remains far above anything visible in a bedroom.

**Do not dither below this floor by skipping pulses.** At these frequencies that folds flicker down
into the low hundreds of hertz — exactly the range to avoid above a bed.

## Three things that bite

### Gate pull-downs are not optional
All C3 GPIOs are high-impedance during reset and early boot. Without a 10 kΩ pull-down on every
gate, gate state during a brownout or watchdog reset is undefined. With them, **off is the hardware
default and firmware must actively ask for light.** For a lamp above a bed this is the difference
between a reboot you sleep through and one you do not.

### Ground routing
Channel returns reach 0.65 A each, 2.4 A combined, switching at 2 kHz. If that current shares a
trace with the MCU's ground reference, the bounce shows up as PWM jitter. Use a wide pour for power
ground and **tie MCU ground to it at exactly one point, at the supply input.** On a home-etched
single-sided board this matters more than it would on a 4-layer stackup — it is the one layout rule
not to compromise.

### USB and the buck will fight
Flashing happens over USB while 24 V may be live; both feed the board's 5 V net. Put a **Schottky in
series between the buck output and the 5 V pin** so the buck cannot back-feed USB.

## Thermal

0.65 A through ~10 mΩ is about **4 mW per MOSFET**. No heatsinking, no thermal pours, no thermal
design. This is why part selection optimises for **gate charge, not R_DS(on)** — fast edges lower
the dimming floor, while conduction loss is irrelevant at this current.

## Parts

Connectors and wire are chosen by Robert. The common +V rail carries up to 2.4 A.

| # | Part | Spec | Qty | Est. PLN |
|---|---|---|---|---|
| 1 | 24 V supply | Sealed external adapter, ≥4 A / 100 W, DC barrel out | 1 | 60–110 |
| 2 | 24 V → 5 V buck | LM2596 module (40 V input), set to 5.0 V, ≥300 mA | 1 | 8–15 |
| 3 | N-ch MOSFET | AOD4184A — 40 V, logic-level, DPAK | 5 | 3–6 ea |
| 4 | Gate resistor | 47–100 Ω, 1/4 W | 5 | ~1 |
| 5 | Gate pull-down | 10 kΩ, 1/4 W | 5 | ~1 |
| 6 | Bulk cap | 1000 µF / 35 V electrolytic | 1 | 3–5 |
| 7 | Decoupling | 100 nF ceramic | ~6 | ~2 |
| 8 | Fuse | 3 A slow-blow + holder, on 24 V input | 1 | 3–6 |
| 9 | TVS diode | SMAJ30A across 24 V input | 1 | 2–4 |
| 10 | Button debounce | 10 kΩ + 100 nF (buttons chosen by Robert) | 2 sets | ~2 |

**Estimated total: 120–180 PLN** against a 300 PLN budget. These are estimates, not quotes —
Allegro and TME return 403 to automated fetches and WebSearch is US-indexed, so no Polish retail
price here was actually read from a listing.

### Part selection notes

- **100 Ω gate resistor** keeps GPIO current near 33 mA, within the C3's limits. Lower buys a lower
  dimming floor but pushes the pin harder.
- **AO3400A** (SOT-23, Q_g ≈ 4 nC) would give faster edges and a lower floor than the AOD4184A, but
  it is a 30 V part on a 24 V rail — only 25% margin. The 40 V part plus a smaller gate resistor is
  the preferred way to buy speed.
- Datasheet figures above are from recollection and the parts' general class. **Confirm Q_g, V_GS(th)
  and V_DS against actual datasheets before ordering.**

## Known deviations

| | Deviation | Why it is accepted |
|---|---|---|
| D1 | **No reverse-polarity protection.** | A series Schottky wastes ~1 W at 2.4 A; a P-channel ideal-diode circuit is more parts than a one-off warrants. The fuse plus a correctly keyed barrel jack is the pragmatic answer. Recorded so it is a decision, not an omission. |
| D2 | Estimated prices, no verified Polish listings. | Automated fetching is blocked; Robert prices at purchase. |
| D3 | All figures calculated, none measured. | Nothing has been built. Every number here is a prediction until the bench says otherwise. Tracked as **TODO-RK-002** (duty floor) and **TODO-RK-003** (MOSFET datasheet parameters) — D3 is retired when those close. |
