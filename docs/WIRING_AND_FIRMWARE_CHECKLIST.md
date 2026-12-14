# Wiring and firmware reconstruction checklist

The report and photographs do not establish a reliable pin-by-pin schematic. Fill this from the actual circuit using continuity checks and measurements.

## Power and ground
- [ ] Identify Arduino power source and rated input.
- [ ] Mark common-ground arrangement for the measurement circuit.
- [ ] Identify regulated 5 V rail and measure it before connecting loads.
- [ ] Confirm no battery or piezo pulse can reach an Arduino pin outside its ratings.

## Piezo and rectifier
- [ ] Record number of discs per tile.
- [ ] Draw series/parallel wiring for each tile.
- [ ] Draw how tile outputs combine.
- [ ] Draw each bridge rectifier and identify diode polarity.
- [ ] Record rectifier output polarity and voltage rating.

## Capacitor and battery path
- [ ] Record capacitor capacitance, voltage rating and polarity.
- [ ] Identify exact energy-conditioning stage before the charger.
- [ ] Record cell count, chemistry, capacity, condition and pack topology.
- [ ] Record TP4056 module count and protection-board presence.
- [ ] Verify charging current and voltage against exact cell specification.
- [ ] Add appropriate fusing/protection and strain relief.

## Arduino I/O map

| Function | Arduino pin | Verified? | Notes |
|---|---|---|---|
| Voltage sensor analog output | A0 | Code-confirmed | Confirm module divider ratio, physical measurement node and ADC scaling |
| LCD SDA | Uno SDA/A4 (standard board mapping) | Board-standard; wiring unverified | Confirm actual module wiring |
| LCD SCL | Uno SCL/A5 (standard board mapping) | Board-standard; wiring unverified | Confirm actual module wiring |
| Optional pulse input | TBD | No | Only if used in firmware |

## Firmware behaviour
- [x] Record LCD I2C address (`0x27`) and library include (`LiquidCrystal_I2C.h`) from supplied sketch.
- [x] Record code assumption: 5000 mV ADC reference and 10-bit ADC (0–1023); actual reference and sensor-divider calibration remain unverified.
- [ ] Define which physical node the LCD voltage represents.
- [x] Record supplied method: threshold crossing above 100 calculated mV, rearmed below 100 mV.
- [ ] Define debounce/refractory interval to avoid double counting.
- [ ] Test false triggers from piezo ringing and electrical noise.
- [ ] Log raw ADC readings and detected events over Serial.
- [ ] Add units and sensible display precision.

Do not fill TBD entries by guessing from wire colours or photographs.
