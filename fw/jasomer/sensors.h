#pragma once

#include <Adafruit_TSL2591.h>
#include <Adafruit_SHT4x.h>
#include <RTClib.h>

extern Adafruit_TSL2591 tsl;
extern Adafruit_SHT4x sht4;
extern RTC_PCF8563 rtc;

struct SensorReading {
  float lux;
  bool overflow;
  // True if this call nudged gain/integration time because ch0 was too
  // close to saturation or too dim to trust - callers doing a warmup pass
  // should keep reading until this is false.
  bool gainAdjusted;
  const char *gainName;
  uint16_t integrationMs;
  uint16_t ch0;
  uint16_t ch1;
  float tempC;
  float humPct;
};

// Initializes I2C and all sensor drivers. Logs status over Serial.
// Returns true if all sensors initialized successfully.
bool sensorsInit();

// Reads TSL2591 raw channels + lux and SHT4x temperature/humidity, prints
// them (plus current gain/integration time) to Serial, nudges the TSL2591
// gain/integration time to keep the raw reading in a healthy range, and
// returns the reading so callers can average it.
SensorReading sensorsReadOnce();
