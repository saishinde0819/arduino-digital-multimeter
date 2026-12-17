# Example wiring (low-voltage prototype only)

| Module / signal | Arduino Nano | Notes |
|---|---|---|
| Voltage divider output | A0 | Divider output must never exceed the ADC reference |
| Resistance divider node | A1 | Use only on a disconnected component/circuit |
| LCD SDA | A4 | I2C |
| LCD SCL | A5 | I2C |
| LCD VCC / GND | 5V / GND | Check LCD backpack voltage compatibility |
| INA219 SDA / SCL | A4 / A5 | Optional I2C current module |
| INA219 VIN+ / VIN- | In series with low-voltage test load | Observe module current and voltage ratings |

## Voltage divider
The example firmware assumes a divider ratio of 5.0. Calculate the actual ratio from the resistor values fitted to your circuit and update `VOLTAGE_DIVIDER_RATIO`. Ensure the maximum possible input, including transients, cannot exceed the divider or Arduino input ratings.

## Resistance measurement
Disconnect power from the circuit and isolate the component before measuring resistance. The example assumes a 10 kΩ reference resistor from +5 V to A1 and the unknown resistor from A1 to GND. Verify this arrangement before use.
