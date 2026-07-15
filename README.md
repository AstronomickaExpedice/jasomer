# Jasoměr

Jasoměr (SQM měřič noční oblohy) navržený a postavený účastníky astronomické
expedice. Zařízení vzniklo jako projekt pro účastníky expedice: sami si
navrhli elektroniku i mechaniku, zařízení vyrobili a následně jím na místě
měřili. Naměřené hodnoty SQM (jas noční oblohy v mag/arcsec²) pak
používali pro porovnání.

## Co zařízení měří

- **Intenzita světla** (TSL2591) - lux, ze kterého se počítá SQM.
- **SQM** (mag/arcsec²) - standardní přepočet z naměřeného lux:
  `SQM ≈ 12.6 - 2.5 * log10(lux)`.
- **Teplota a vlhkost** (SHT4x) - pro kontext měření a kondenzaci na
  senzoru.
- **Napětí baterie** - orientační stav napájení.

Zařízení běží na Seeed XIAO ESP32C3, mezi měřeními jde do deep sleep a
probouzí se tlačítkem. Výsledky se vypisují na Serial (CSV, řádky s
komentáři začínají `#`) a zobrazují na OLED displeji.

## Struktura repozitáře

- `jasomer/` - KiCad projekt (schéma + deska), vlastní návrh účastníků.
- `fw/jasomer/` - ostrý firmware zařízení (auto-gain, průměrování měření,
  výpočet SQM, deep sleep, čtení baterie).
- `fw/jasomer_edu/` - zjednodušená výuková verze firmwaru pro účastníky,
  kteří se s vývojem teprve seznamují - postupně se odkomentovávají
  jednotlivé funkční bloky (tlačítko, senzory, displej) a je tam
  připravené místo pro doprogramování auto-gain.
- `fw/button_wake_test/` - izolovaný test probouzení z deep sleep
  tlačítkem, použitý při ladění wakeup logiky.

## Hardware

- Seeed XIAO ESP32C3
- TSL2591 (světlo)
- SHT4x (teplota/vlhkost)
- SSD1306 OLED displej
- PCF8563 RTC
- Tlačítko pro probuzení ze spánku
