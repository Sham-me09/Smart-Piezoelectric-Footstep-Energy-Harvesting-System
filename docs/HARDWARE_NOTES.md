# Hardware engineering notes

This is a running notebook for verified details that do not yet belong in the top-level README.

## Baseline from Group B13 report
- Controller: Arduino Uno R3.
- Display: 16×2 LCD with I2C module.
- Transducers: 35 mm piezoelectric ceramic discs.
- Rectification: 1N5819 Schottky diodes (16 listed).
- Capacitors: 100 µF in the BOM; 100 µF and 1000 µF in methodology.
- Measurement: 0–25 V voltage detection module.
- Storage: 18650 Li-ion cells, holders and TP4056 Type-C charging modules.
- Regulation: MT3608 boost converter after the battery in the proposed design.
- Loads: LED and mini DC fan.

## Measurement record
The report states an approximate 24–27 V open-circuit reading under some conditions. It does not report corresponding current, loaded power, energy per step, or measurement uncertainty. Treat this as an observation to reproduce, not a guaranteed specification.

## Record every future change
For each circuit or mechanical change, record date/contributor, exact component and ratings, schematic revision/photo, what changed and why, test method/instrument, raw readings with units, repeatability, and safety checks.

Do not infer usable power from open-circuit voltage. Record voltage and current under a known load, then calculate `P = V × I`. For a capacitor, estimate stored energy using `E = ½ C V²`, with capacitance in farads and voltage in volts.
