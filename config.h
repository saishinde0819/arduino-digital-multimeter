#pragma once

#define VOLTAGE_INPUT_PIN A0
#define RESISTANCE_INPUT_PIN A1
#define LCD_ADDRESS 0x27

// Example divider: R_TOP = 30k, R_BOTTOM = 7.5k gives ratio 5.
// Replace with measured resistor values and verify maximum input voltage.
const float VOLTAGE_DIVIDER_RATIO = 5.0f;
const float ADC_REFERENCE_V = 5.0f;
const float ADC_MAX_COUNT = 1023.0f;

// Resistance mode example. Use a known, measured reference resistor.
const float REFERENCE_RESISTOR_OHMS = 10000.0f;

const unsigned long SAMPLE_INTERVAL_MS = 500;
