#include <Arduino.h>
#include "esp_sleep.h"
#include "driver/gpio.h"
#include "pins.h"
#include "power.h"
#include "sleep.h"

void sleepLogWakeupCause() {
  esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
  switch (cause) {
    case ESP_SLEEP_WAKEUP_GPIO:
      Serial.println("# Wakeup: GPIO (button)");
      break;
    default:
      Serial.println("# Wakeup: cold boot / reset");
      break;
  }
}

void enterDeepSleep() {
  digitalWrite(PIN_LED, LOW);
  powerPeripheralsOff();

  // Deep sleep disables the GPIO output drivers by default, so PIN_LED and
  // PIN_PERIPH_PWR would float (and could drift back to a state that
  // re-powers peripherals / lights the LED) for the whole sleep duration.
  // Holding them latches the last digitalWrite() value until released by
  // sleepReleaseGpioHold() after waking up.
  gpio_hold_en((gpio_num_t)PIN_LED);
  gpio_hold_en((gpio_num_t)PIN_PERIPH_PWR);
  gpio_deep_sleep_hold_en();

  // ESP32-C3 has no ext0/ext1 wakeup, GPIO deep-sleep wakeup is used instead.
  // Only GPIO0-5 support it. Button is active LOW (pulled up on the PCB,
  // pulled low when pressed).
  uint64_t pinMask = (1ULL << PIN_BUTTON);
  esp_err_t err = esp_deep_sleep_enable_gpio_wakeup(pinMask, ESP_GPIO_WAKEUP_GPIO_LOW);
  if (err != ESP_OK) {
    Serial.print("# esp_deep_sleep_enable_gpio_wakeup failed: ");
    Serial.println(err);
  }
  Serial.flush();

  esp_deep_sleep_start();
}

void sleepReleaseGpioHold() {
  gpio_hold_dis((gpio_num_t)PIN_LED);
  gpio_hold_dis((gpio_num_t)PIN_PERIPH_PWR);
}
