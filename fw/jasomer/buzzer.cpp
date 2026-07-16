#include <Arduino.h>
#include "pins.h"
#include "buzzer.h"

static const unsigned long BUZZER_DURATION_MS = 100;

void buzzerInit() {
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
}

void buzzerBeep() {
  // Self-oscillating (active) buzzer with its own driver - just needs to
  // be driven HIGH, no PWM tone required.
  digitalWrite(PIN_BUZZER, HIGH);
  delay(BUZZER_DURATION_MS);
  digitalWrite(PIN_BUZZER, LOW);
}
