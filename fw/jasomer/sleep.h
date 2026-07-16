#pragma once

// Logs the reason the MCU woke up (cold boot / button) via Serial.
void sleepLogWakeupCause();

// Powers down peripherals, arms the button (PIN_BUTTON) as the wakeup
// source and enters deep sleep. Does not return.
void enterDeepSleep();

// Releases the GPIO hold placed on PIN_PERIPH_PWR/PIN_LED by enterDeepSleep()
// so they can be driven normally again. Call once at the start of setup(),
// before touching those pins.
void sleepReleaseGpioHold();
