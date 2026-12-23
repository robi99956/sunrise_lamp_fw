#include <Arduino.h>

#include "duty.h"

namespace {

// R, G, B, WW, CW. Fixed by the board: GPIO2/8/9 are strapping pins, 18/19 are
// USB and 20/21 are the debug UART. See docs/power-stage.md.
constexpr int kChannelPins[] = {0, 1, 3, 4, 5};

constexpr uint32_t kPwmHz = 2000;

}  // namespace

void setup() {
  // Drive every gate low before handing the pin to LEDC. The hardware
  // pull-downs already hold the gates down while the GPIOs are high-impedance
  // through reset; this carries that state across the handover so there is no
  // window in which a channel can be driven.
  for (const int pin : kChannelPins) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }

  for (const int pin : kChannelPins) {
    ledcAttach(pin, kPwmHz, light::kDutyBits);
    ledcWrite(pin, 0);
  }
}

void loop() {}
