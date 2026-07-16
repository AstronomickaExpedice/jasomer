#include <Arduino.h>
#include "pins.h"
#include "power.h"

void powerPeripheralsOn() {
  digitalWrite(PIN_PERIPH_PWR, LOW);
  delay(20); // let rails/sensors stabilize before I2C init
}

void powerPeripheralsOff() {
  digitalWrite(PIN_PERIPH_PWR, HIGH);
}

uint32_t powerReadBatteryMilliVolts() {
  uint32_t adcMv = analogReadMilliVolts(PIN_VBAT);
  return adcMv * 2; // undo the 1:1 divider
}
