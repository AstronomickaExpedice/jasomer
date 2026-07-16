#include <math.h>
#include "pins.h"
#include "power.h"
#include "sensors.h"
#include "display.h"
#include "sleep.h"
#include "buzzer.h"

static const uint8_t MEASURE_COUNT = 10;
static const unsigned long MEASURE_INTERVAL_MS = 2000;
static const unsigned long HEARTBEAT_BLINK_MS = 5;

// Upper bound on throwaway reads before the averaged run, purely to let
// autoAdjustGainTiming settle on a stable gain/timing. gainStep/timeStep
// persist across deep sleep (RTC memory), so after the first wake this
// usually converges in 0-1 reads, but a worst case (4 gain steps + 6 timing
// steps, one full extreme to the other) needs up to 3+5=8 nudges - 12 gives
// headroom without risking an infinite loop if a sensor read is flaky.
static const uint8_t AUTOGAIN_WARMUP_MAX = 12;

void setup() {
  Serial.begin(115200);

  // Release the GPIO hold enterDeepSleep() placed on PIN_LED/PIN_PERIPH_PWR
  // before touching them, otherwise the pins ignore pinMode()/digitalWrite().
  sleepReleaseGpioHold();

  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_PERIPH_PWR, OUTPUT);
  // Pull-ups for PIN_BUTTON/PIN_RTC_INT are provided on the PCB.
  pinMode(PIN_BUTTON, INPUT);
  pinMode(PIN_RTC_INT, INPUT);
  pinMode(PIN_VBAT, INPUT);
  buzzerInit();

  sleepLogWakeupCause();

  powerPeripheralsOn();

  if (!sensorsInit()) {
    Serial.println("# One or more sensors failed to initialize");
  }

  if (!displayInit()) {
    Serial.println("# Display failed to initialize");
  }

  Serial.println("# Jasomer ready");
  buzzerBeep();

  Serial.println("# Auto-gain warmup...");
  for (uint8_t i = 0; i < AUTOGAIN_WARMUP_MAX; i++) {
    digitalWrite(PIN_LED, HIGH);
    delay(HEARTBEAT_BLINK_MS);
    digitalWrite(PIN_LED, LOW);

    displayOff();
    SensorReading r = sensorsReadOnce();
    displayOn();
    displayShowReadings(r.lux, r.overflow, r.gainName, r.integrationMs, r.ch0,
                         r.ch1, r.tempC, r.humPct);

    // Once a read no longer nudges gain/timing, the sensor has settled -
    // no need to burn through the rest of the warmup budget.
    if (!r.gainAdjusted) {
      break;
    }
  }

  float luxSum = 0;
  uint8_t luxSamples = 0;
  float tempSum = 0;
  float humSum = 0;

  for (uint8_t i = 0; i < MEASURE_COUNT; i++) {
    // Brief heartbeat pulse so the LED never overlaps the measurement.
    digitalWrite(PIN_LED, HIGH);
    delay(HEARTBEAT_BLINK_MS);
    digitalWrite(PIN_LED, LOW);

    // OLED off for the duration of the measurement so it doesn't leak
    // light into the TSL2591 reading.
    displayOff();
    SensorReading r = sensorsReadOnce();
    displayOn();
    displayShowReadings(r.lux, r.overflow, r.gainName, r.integrationMs, r.ch0,
                         r.ch1, r.tempC, r.humPct);

    // Overflowed lux readings aren't numerically meaningful, so they're
    // excluded from the lux average but temp/humidity are always valid.
    if (!r.overflow) {
      luxSum += r.lux;
      luxSamples++;
    }
    tempSum += r.tempC;
    humSum += r.humPct;

    if (i < MEASURE_COUNT - 1) {
      delay(MEASURE_INTERVAL_MS - HEARTBEAT_BLINK_MS);
    }
  }

  bool luxOverflow = luxSamples == 0;
  float avgLux = luxOverflow ? 0 : luxSum / luxSamples;
  float avgTemp = tempSum / MEASURE_COUNT;
  float avgHum = humSum / MEASURE_COUNT;

  // Standard lux -> SQM (mag/arcsec^2) approximation.
  bool sqmValid = !luxOverflow && avgLux > 0;
  float sqm = sqmValid ? 12.6f - 2.5f * log10f(avgLux) : 0;

  uint32_t batteryMv = powerReadBatteryMilliVolts();

  Serial.print("# Average over ");
  Serial.print(MEASURE_COUNT);
  Serial.print(" samples: lux=");
  if (luxOverflow) {
    Serial.print("overflow");
  } else {
    Serial.print(avgLux, 4);
  }
  Serial.print(", temp_c=");
  Serial.print(avgTemp, 1);
  Serial.print(", hum_pct=");
  Serial.print(avgHum, 1);
  Serial.print(", sqm=");
  if (sqmValid) {
    Serial.print(sqm, 2);
  } else {
    Serial.print("n/a");
  }
  Serial.print(", battery_mv=");
  Serial.println(batteryMv);

  displayShowAverage(avgLux, luxOverflow, avgTemp, avgHum, sqm, sqmValid,
                      MEASURE_COUNT, batteryMv);
  buzzerBeep();
  delay(10000);
  displayOff();

  Serial.println("# Measurements done, entering deep sleep");
  Serial.flush();

  // Powers off peripherals (PIN_PERIPH_PWR -> HIGH) and arms PIN_BUTTON as
  // the wakeup interrupt. Does not return; a button press restarts from
  // setup() again.
  enterDeepSleep();
}

void loop() {
  // Unreachable - setup() always ends in enterDeepSleep().
}
