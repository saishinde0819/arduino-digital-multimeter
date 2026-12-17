# Digital Multimeter Project (Arduino-Based Educational Prototype)

An Arduino Nano-based learning project for measuring DC voltage, current (with an external current-sense module), and resistance, then displaying readings on a 16x2 I2C LCD.

## Features
- DC voltage measurement through a resistor divider
- Current measurement through an INA219 module (optional)
- Resistance measurement using a known reference resistor
- 16x2 I2C LCD display
- Serial monitor output
- Basic calibration and test documentation

## Hardware
- Arduino Nano (ATmega328P)
- 16x2 LCD with I2C backpack
- Precision resistor divider components
- Reference resistor for resistance measurement
- INA219 current sensor module (optional)
- Breadboard, wires and a regulated low-voltage test source

## Quick start
1. Read `docs/safety.md` and `docs/wiring.md`.
2. Check all resistor values and LCD I2C address.
3. Install the `LiquidCrystal_I2C` library.
4. If using current measurement, install `Adafruit INA219` and enable `USE_INA219` in the sketch.
5. Open `firmware/digital_multimeter.ino` in Arduino IDE.
6. Select Arduino Nano and upload.
7. Verify each measurement using a trusted multimeter before recording accuracy.

## Limitations
This is a low-voltage educational prototype, not a certified handheld multimeter. It does not measure AC, mains voltage, high voltage, frequency, capacitance, inductance, or continuity. Never connect it to mains, a wall outlet, or an unknown circuit. The voltage divider and current sensor have limited ratings; check the exact module specifications.
