#pragma once

// Peripheral power rail control (PIN_PERIPH_PWR, active LOW).
void powerPeripheralsOn();
void powerPeripheralsOff();

// Reads battery voltage via PIN_VBAT (D3 = GPIO5, ADC2_CH0) behind a 1:1
// (equal-resistor) divider, i.e. the ADC sees half of VBAT. Returns
// millivolts of the battery itself (already scaled back up).
uint32_t powerReadBatteryMilliVolts();
