#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"

// Optional current sensing:
// Install Adafruit INA219 and uncomment the define below.
// #define USE_INA219
#ifdef USE_INA219
#include <Adafruit_INA219.h>
Adafruit_INA219 ina219;
bool ina219Ready = false;
#endif

LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);
unsigned long lastSample = 0;

float readAdcVoltage(uint8_t pin) {
  long total = 0;
  for (int i = 0; i < 16; i++) {
    total += analogRead(pin);
    delay(2);
  }
  float average = total / 16.0f;
  return average * ADC_REFERENCE_V / ADC_MAX_COUNT;
}

float measureDcVoltage() {
  return readAdcVoltage(VOLTAGE_INPUT_PIN) * VOLTAGE_DIVIDER_RATIO;
}

float measureResistance() {
  // Assumes the unknown resistor is connected from A1 to GND,
  // with the reference resistor connected from +5V to A1.
  // Disconnect external circuits before using resistance mode.
  int raw = analogRead(RESISTANCE_INPUT_PIN);
  if (raw <= 1) return 0.0f;
  if (raw >= 1022) return -1.0f; // open/over-range indication
  float nodeV = raw * ADC_REFERENCE_V / ADC_MAX_COUNT;
  return REFERENCE_RESISTOR_OHMS * nodeV / (ADC_REFERENCE_V - nodeV);
}

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Digital Meter");
  lcd.setCursor(0, 1);
  lcd.print("Prototype");
  delay(1200);

#ifdef USE_INA219
  ina219Ready = ina219.begin();
#endif
}

void loop() {
  if (millis() - lastSample < SAMPLE_INTERVAL_MS) return;
  lastSample = millis();

  float voltage = measureDcVoltage();
  float resistance = measureResistance();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("DC V: ");
  lcd.print(voltage, 2);

  lcd.setCursor(0, 1);
  if (resistance < 0) {
    lcd.print("R: Over range");
  } else {
    lcd.print("R: ");
    if (resistance >= 1000.0f) {
      lcd.print(resistance / 1000.0f, 2);
      lcd.print(" kOhm");
    } else {
      lcd.print(resistance, 0);
      lcd.print(" Ohm");
    }
  }

  Serial.print("DC voltage (V): ");
  Serial.println(voltage, 3);

  if (resistance < 0) {
    Serial.println("Resistance: over range/open circuit");
  } else {
    Serial.print("Resistance (ohm): ");
    Serial.println(resistance, 1);
  }

#ifdef USE_INA219
  if (ina219Ready) {
    float current_mA = ina219.getCurrent_mA();
    Serial.print("Current (mA): ");
    Serial.println(current_mA, 2);
  } else {
    Serial.println("INA219 unavailable");
  }
#endif
}
