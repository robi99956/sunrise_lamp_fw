#include "arduino_quiet.h"  // never include <Arduino.h> directly — see header

#include "duty.h"

namespace {

// R, G, B, WW, CW. Fixed by the board: GPIO2/8/9 are strapping pins, 18/19 are
// USB and 20/21 are the debug UART. See docs/power-stage.md.
constexpr uint8_t kChannelPins[] = {0, 1, 3, 4, 5};

constexpr uint32_t kPwmHz = 2000;

}  // namespace

void setup() {
  // Drive every gate low before handing the pin to LEDC. The hardware
  // pull-downs already hold the gates down while the GPIOs are high-impedance
  // through reset; this carries that state across the handover so there is no
  // window in which a channel can be driven.
  for (const uint8_t pin : kChannelPins) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }

  for (const uint8_t pin : kChannelPins) {
    // ledcAttach's result is ignored deliberately: if attaching fails the pin
    // keeps the LOW set above and its hardware pull-down, so the failure mode
    // is a dark channel. There is nowhere to report it yet.
    ledcAttach(pin, kPwmHz, light::kDutyBits);
    ledcWrite(pin, 0u);
  }
}

void loop() {}
