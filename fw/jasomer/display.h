#pragma once

#include <Adafruit_SSD1306.h>

#define OLED_WIDTH  128
#define OLED_HEIGHT 32

extern Adafruit_SSD1306 display;

// Initializes the SSD1306 OLED. Returns true on success.
bool displayInit();

// Renders the latest sensor readings (lux + gain/integration, temp/hum) to
// the OLED. Pass overflow=true when the TSL2591 channel is saturated.
void displayShowReadings(float lux, bool overflow, const char *gainName,
                          uint16_t integrationMs, uint16_t ch0, uint16_t ch1,
                          float tempC, float humPct);

// Renders the average of sampleCount measurements taken this wake cycle,
// plus the SQM (mag/arcsec^2) derived from the averaged lux and the
// battery voltage read this cycle.
void displayShowAverage(float lux, bool overflow, float tempC, float humPct,
                         float sqm, bool sqmValid, uint8_t sampleCount,
                         uint32_t batteryMv);

// Turns the OLED panel off/on (controller stays initialized). Used to
// blank the display during lux measurements so it doesn't leak light.
void displayOff();
void displayOn();
