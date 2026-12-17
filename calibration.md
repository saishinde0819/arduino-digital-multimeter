# Calibration procedure

1. Measure the divider resistors with a trusted DMM.
2. Calculate `ratio = (R_TOP + R_BOTTOM) / R_BOTTOM`.
3. Update `VOLTAGE_DIVIDER_RATIO` in `config.h`.
4. Apply known low-voltage DC values from a current-limited source.
5. Compare readings with a trusted calibrated meter at several points.
6. Measure the reference resistor and update `REFERENCE_RESISTOR_OHMS`.
7. Record error, test range, ambient conditions and reference instrument.

Do not claim accuracy or measurement range without test records.
