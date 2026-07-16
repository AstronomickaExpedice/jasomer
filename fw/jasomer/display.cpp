#include <Arduino.h>
#include "display.h"

Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);

bool displayInit() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("# SSD1306: FAILED");
    return false;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Jasomer");
  display.display();

  Serial.println("# SSD1306: OK");
  return true;
}

void displayShowReadings(float lux, bool overflow, const char *gainName,
                          uint16_t integrationMs, uint16_t ch0, uint16_t ch1,
                          float tempC, float humPct) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.print("Lux: ");
  if (overflow) {
    display.print("overflow");
  } else {
    display.print(lux, 4);
  }

  display.setCursor(0, 8);
  display.print("G: ");
  display.print(gainName);
  display.print(" I: ");
  display.print(integrationMs);
  display.print("ms");

  display.setCursor(0, 16);
  display.print("RAW: ");
  display.print(ch0);
  display.print(" ");
  display.print(ch1);

  display.setCursor(0, 24);
  display.print("T: ");
  display.print(tempC, 1);
  display.print(" C  H: ");
  display.print(humPct, 1);
  display.print(" %");

  display.display();
}

void displayShowAverage(float lux, bool overflow, float tempC, float humPct,
                         float sqm, bool sqmValid, uint8_t sampleCount,
                         uint32_t batteryMv) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.print("Avg Lux: ");
  if (overflow) {
    display.print("overflow");
  } else {
    display.print(lux, 4);
  }

  display.setCursor(0, 8);
  display.print("N: ");
  display.print(sampleCount);
  display.print("  SQM: ");
  if (sqmValid) {
    display.print(sqm, 2);
  } else {
    display.print("n/a");
  }

  display.setCursor(0, 16);
  display.print("T: ");
  display.print(tempC, 1);
  display.print(" C  H: ");
  display.print(humPct, 1);
  display.print(" %");

  display.setCursor(0, 24);
  display.print("Bat: ");
  display.print(batteryMv / 1000.0f, 2);
  display.print(" V");

  display.display();
}

void displayOff() {
  display.ssd1306_command(SSD1306_DISPLAYOFF);
}

void displayOn() {
  display.ssd1306_command(SSD1306_DISPLAYON);
}
