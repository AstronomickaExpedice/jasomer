#pragma once

// Configures PIN_BUZZER as an output. Call once in setup().
void buzzerInit();

// Short blocking beep, used as an audible cue (power-on, average shown).
void buzzerBeep();
