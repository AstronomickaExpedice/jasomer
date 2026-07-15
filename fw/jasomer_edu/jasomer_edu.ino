// Jasomer - vyukova verze
//
// Tenhle sketch je zamerne minimalisticky. Ve vychozim stavu jen blika
// LED a do Serial Monitoru vypisuje cislo smycky - nic vic. Dalsi funkce
// (tlacitko, senzor svetla, senzor teploty/vlhkosti, OLED displej) jsou
// uz napsane, ale schvalne OKOMENTOVANE (obycejnym "//", zadne #if).
//
// Postup: najdi blok, ktery chces pridat (jsou ocislovane a oznacene
// "BLOK N"), odkomentuj VSECHNY jeho casti (v deklaracich nahore, v
// setup() i v loop()), znovu nahraj firmware a over si v Serial Monitoru
// (a pripadne na displeji), ze to funguje. Pak pokracuj dalsim blokem.
//
// Doporucene poradi:
//   1. BLOK 1 - tlacitko
//   2. BLOK 2 - senzor svetla (TSL2591)
//   3. BLOK 3 - senzor teploty a vlhkosti (SHT4x)
//   4. BLOK 4 - OLED displej
//
// Az budou vsechny 4 bloky odkomentovane a funkcni, podivej se do loop()
// na oznaceni ">>> MISTO PRO AUTOGAIN <<<" - tam je pripravene misto a
// napoveda, jak si sam/a doprogramovat automaticke nastavovani citlivosti
// senzoru svetla (a dalsi vylepseni).

#include <Wire.h>

// ---- BLOK 2: senzor svetla (TSL2591) - #include ----
// #include <Adafruit_TSL2591.h>

// ---- BLOK 3: senzor teploty a vlhkosti (SHT4x) - #include ----
// #include <Adafruit_SHT4x.h>

// ---- BLOK 4: OLED displej (SSD1306) - #include ----
// #include <Adafruit_SSD1306.h>

// Piny na desce Seeed XIAO ESP32C3 (jasomer PCB).
static const uint8_t PIN_LED        = D7;
static const uint8_t PIN_BUTTON     = D0; // pull-up je na desce - BLOK 1
static const uint8_t PIN_PERIPH_PWR = D2; // napajeni senzoru/OLED, aktivni LOW - BLOK 2/3/4

static const unsigned long LOOP_DELAY_MS = 1000;
static const unsigned long LED_BLINK_MS = 50;

// ---- BLOK 2: objekt senzoru svetla ----
// Adafruit_TSL2591 tsl = Adafruit_TSL2591(2591);

// ---- BLOK 3: objekt senzoru teploty a vlhkosti ----
// Adafruit_SHT4x sht4 = Adafruit_SHT4x();

// ---- BLOK 4: objekt OLED displeje ----
// Adafruit_SSD1306 display(128, 32, &Wire, -1);

unsigned long loopCount = 0;

void setup() {
  Serial.begin(115200);
  delay(200);

  pinMode(PIN_LED, OUTPUT);

  // ---- BLOK 1: tlacitko ----
  // pinMode(PIN_BUTTON, INPUT);

  // ---- BLOK 2/3/4: napajeni senzoru + I2C sbernice ----
  // Senzory a OLED sedi na spolecnem napajecim railu (PIN_PERIPH_PWR) a
  // komunikuji po I2C (Wire). Odkomentuj tenhle blok spolu s PRVNIM
  // senzorem, ktery pridavas (staci jednou, dalsi senzory uz Wire.begin()
  // znovu volat nemusi).
  // pinMode(PIN_PERIPH_PWR, OUTPUT);
  // digitalWrite(PIN_PERIPH_PWR, LOW);
  // delay(20); // dej napajeni chvilku na ustaleni, nez se ozveme po I2C
  // Wire.begin();

  // ---- BLOK 2: inicializace senzoru svetla ----
  // if (tsl.begin()) {
  //   tsl.setGain(TSL2591_GAIN_MED);
  //   tsl.setTiming(TSL2591_INTEGRATIONTIME_100MS);
  //   Serial.println("TSL2591: OK");
  // } else {
  //   Serial.println("TSL2591: FAILED");
  // }

  // ---- BLOK 3: inicializace senzoru teploty a vlhkosti ----
  // if (sht4.begin()) {
  //   sht4.setPrecision(SHT4X_HIGH_PRECISION);
  //   Serial.println("SHT41: OK");
  // } else {
  //   Serial.println("SHT41: FAILED");
  // }

  // ---- BLOK 4: inicializace OLED displeje ----
  // if (display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
  //   display.clearDisplay();
  //   display.setTextSize(1);
  //   display.setTextColor(SSD1306_WHITE);
  //   display.setCursor(0, 0);
  //   display.println("Jasomer EDU");
  //   display.display();
  //   Serial.println("OLED: OK");
  // } else {
  //   Serial.println("OLED: FAILED");
  // }

  Serial.println("Setup hotovo");
}

void loop() {
  loopCount++;

  // LED bliknuti - vzdy aktivni, jednoduchy "heartbeat", ze zarizeni zije
  // a smycka bezi. Na tomhle bloku je videt, jak casto se loop() opakuje.
  digitalWrite(PIN_LED, HIGH);
  delay(LED_BLINK_MS);
  digitalWrite(PIN_LED, LOW);

  Serial.print("Smycka c. ");
  Serial.println(loopCount);

  // ---- BLOK 1: precti stav tlacitka ----
  // Tlacitko je zapojene proti GND a ma pull-up primo na desce, takze v
  // klidu cte HIGH a stiskem se stahne na LOW.
  // bool pressed = digitalRead(PIN_BUTTON) == LOW;
  // Serial.print("Tlacitko: ");
  // Serial.println(pressed ? "stisknuto" : "uvolneno");

  // ---- BLOK 2: precti intenzitu svetla (TSL2591) ----
  // Tenhle blok pouziva PEVNY gain a integracni cas (GAIN_MED, 100ms) -
  // jednoduche na pochopeni, ale ma to limity: v hodne tmavem prostredi
  // bude "ch0"/"ch1" skoro na nule (slaby, nedovery hodny signal) a v
  // hodne jasnem prostredi to naopak "preteče" (overflow) - senzor uz
  // vic nez maximalni hodnotu ukazat neumi, i kdyz je svetla jeste vic.
  //
  // >>> MISTO PRO AUTOGAIN <<<
  // Az tenhle blok zprovoznis a overis, ze cteni funguje, zkus si presne
  // sem doplnit logiku, ktera si po kazdem cteni SAMA upravi gain a/nebo
  // integracni cas podle toho, jak blizko je "ch0" k saturaci. Podle
  // datasheetu TSL2591 je maximalni hodnota ch0 pri 100ms integraci
  // 36863, pri delsich casech 65535. Napad na postup:
  //   - kdyz je ch0 vyssi nez ~80 % maxima -> hrozi overflow, sniz
  //     citlivost (kratsi integracni cas, nebo pokud uz je na minimu,
  //     nizsi gain),
  //   - kdyz je ch0 nizsi nez ~10 % maxima -> signal je slaby, zvys
  //     citlivost (vyssi gain, nebo pokud uz je na maximu, delsi
  //     integracni cas),
  //   - jinak nech nastaveni beze zmeny.
  // Dalsi napady na rozsireni na stejnem miste, az autogain zvladnes:
  //   - prumerovani z vice cteni misto jednoho,
  //   - prevod lux -> SQM (mag/arcsec^2): SQM = 12.6 - 2.5*log10(lux),
  //   - ulozeni aktualniho gain/integracniho casu pres deep sleep do RTC
  //     pameti (RTC_DATA_ATTR), aby se po probuzeni nezacinalo od znovu,
  //   - cteni napeti baterie pred uspanim.
  //
  // uint32_t lum = tsl.getFullLuminosity();
  // uint16_t ch0 = lum & 0xFFFF;
  // uint16_t ch1 = lum >> 16;
  // float lux = tsl.calculateLux(ch0, ch1);
  // Serial.print("Lux: ");
  // Serial.print(lux, 2);
  // Serial.print("  Raw ch0/ch1: ");
  // Serial.print(ch0);
  // Serial.print("/");
  // Serial.println(ch1);

  // ---- BLOK 3: precti teplotu a vlhkost (SHT4x) ----
  // sensors_event_t humidity, temp;
  // sht4.getEvent(&humidity, &temp);
  // Serial.print("Teplota: ");
  // Serial.print(temp.temperature, 1);
  // Serial.print(" C  Vlhkost: ");
  // Serial.print(humidity.relative_humidity, 1);
  // Serial.println(" %");

  // ---- BLOK 4: zobraz hodnoty na OLED ----
  // display.clearDisplay();
  // display.setTextSize(1);
  // display.setTextColor(SSD1306_WHITE);
  // display.setCursor(0, 0);
  // display.print("Smycka: ");
  // display.println(loopCount);
  // display.display();

  delay(LOOP_DELAY_MS);
}
