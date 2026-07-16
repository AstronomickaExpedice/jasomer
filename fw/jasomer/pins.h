#pragma once

// Seeed XIAO ESP32C3 pin mapping (jasoměr)
static const uint8_t PIN_LED        = D8; // status/heartbeat LED
static const uint8_t PIN_BUTTON     = D0; // wakeup button, EXT interrupt
static const uint8_t PIN_RTC_INT    = D1; // PCF8563 /INT, EXT interrupt
static const uint8_t PIN_PERIPH_PWR = D2; // peripheral power enable, active LOW
static const uint8_t PIN_VBAT       = D3; // battery voltage sense (ADC)
static const uint8_t PIN_BUZZER     = D10; // piezo buzzer
