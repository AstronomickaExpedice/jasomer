#include <Arduino.h>
#include <Wire.h>
#include "sensors.h"
#include "display.h"

Adafruit_TSL2591 tsl = Adafruit_TSL2591(2591);
Adafruit_SHT4x sht4 = Adafruit_SHT4x();
RTC_PCF8563 rtc;

// Gain/integration steps in increasing order of sensitivity.
static const tsl2591Gain_t GAIN_STEPS[] = {TSL2591_GAIN_LOW, TSL2591_GAIN_MED,
                                            TSL2591_GAIN_HIGH,
                                            TSL2591_GAIN_MAX};
static const char *GAIN_NAMES[] = {"1x", "25x", "428x", "9876x"};
static const uint8_t GAIN_STEP_COUNT = 4;

static const tsl2591IntegrationTime_t TIME_STEPS[] = {
    TSL2591_INTEGRATIONTIME_100MS, TSL2591_INTEGRATIONTIME_200MS,
    TSL2591_INTEGRATIONTIME_300MS, TSL2591_INTEGRATIONTIME_400MS,
    TSL2591_INTEGRATIONTIME_500MS, TSL2591_INTEGRATIONTIME_600MS};
static const uint16_t TIME_STEP_MS[] = {100, 200, 300, 400, 500, 600};
static const uint8_t TIME_STEP_COUNT = 6;

// Survive deep sleep in RTC memory so each wake resumes at the gain/timing
// that worked last time instead of re-settling from GAIN_MED/100ms.
RTC_DATA_ATTR static int8_t gainStep = 1;
RTC_DATA_ATTR static int8_t timeStep = 0;

bool sensorsInit() {
  Wire.begin();

  bool ok = true;

  if (tsl.begin()) {
    tsl.setGain(GAIN_STEPS[gainStep]);
    tsl.setTiming(TIME_STEPS[timeStep]);
    Serial.println("# TSL25911: OK");
  } else {
    Serial.println("# TSL25911: FAILED");
    ok = false;
  }

  if (sht4.begin()) {
    sht4.setPrecision(SHT4X_HIGH_PRECISION);
    Serial.println("# SHT41: OK");
  } else {
    Serial.println("# SHT41: FAILED");
    ok = false;
  }

  if (rtc.begin()) {
    Serial.println("# PCF8563: OK");
  } else {
    Serial.println("# PCF8563: FAILED");
    ok = false;
  }

  return ok;
}

// CH0 saturates at 36863 counts with 100ms integration, 65535 otherwise
// (TSL2591 datasheet).
static uint16_t maxCountFor(int8_t timeStepIdx) {
  return timeStepIdx == 0 ? 36863 : 65535;
}

// Nudges gain/integration one step per call - toward more sensitivity when
// the raw channel is too dim to trust, toward less when it's near
// saturation - so consecutive readings settle instead of oscillating.
// Returns true if it changed anything, so callers know the reading they
// just took was still under adjustment.
static bool autoAdjustGainTiming(uint16_t ch0) {
  uint16_t maxCount = maxCountFor(timeStep);

  if (ch0 >= maxCount * 0.8) {
    if (timeStep > 0) {
      timeStep--;
    } else if (gainStep > 0) {
      gainStep--;
    } else {
      return false;
    }
  } else if (ch0 <= maxCount * 0.1) {
    if (gainStep < GAIN_STEP_COUNT - 1) {
      gainStep++;
    } else if (timeStep < TIME_STEP_COUNT - 1) {
      timeStep++;
    } else {
      return false;
    }
  } else {
    return false;
  }

  tsl.setGain(GAIN_STEPS[gainStep]);
  tsl.setTiming(TIME_STEPS[timeStep]);
  return true;
}

SensorReading sensorsReadOnce() {
  uint32_t lum = tsl.getFullLuminosity();
  uint16_t ch1_ir = lum >> 16;
  uint16_t ch0_full = lum & 0xFFFF;
  float lux = tsl.calculateLux(ch0_full, ch1_ir);
  bool overflow = ch0_full >= maxCountFor(timeStep) || ch1_ir >= maxCountFor(timeStep);

  sensors_event_t humidity, temp;
  sht4.getEvent(&humidity, &temp);

  static bool headerPrinted = false;
  if (!headerPrinted) {
    Serial.println("ch0,ch1,gain,integration_ms,lux,temp_c,hum_pct");
    headerPrinted = true;
  }

  Serial.print(ch0_full);
  Serial.print(',');
  Serial.print(ch1_ir);
  Serial.print(',');
  Serial.print(GAIN_NAMES[gainStep]);
  Serial.print(',');
  Serial.print(TIME_STEP_MS[timeStep]);
  Serial.print(',');
  if (overflow || lux < 0) {
    Serial.print("overflow");
  } else {
    Serial.print(lux, 4);
  }
  Serial.print(',');
  Serial.print(temp.temperature, 1);
  Serial.print(',');
  Serial.println(humidity.relative_humidity, 1);

  bool adjusted = autoAdjustGainTiming(ch0_full);

  SensorReading reading;
  reading.lux = lux;
  reading.overflow = overflow || lux < 0;
  reading.gainAdjusted = adjusted;
  reading.gainName = GAIN_NAMES[gainStep];
  reading.integrationMs = TIME_STEP_MS[timeStep];
  reading.ch0 = ch0_full;
  reading.ch1 = ch1_ir;
  reading.tempC = temp.temperature;
  reading.humPct = humidity.relative_humidity;
  return reading;
}
