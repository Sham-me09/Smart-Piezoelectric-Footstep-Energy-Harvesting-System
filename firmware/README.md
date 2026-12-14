# Arduino firmware — LCD voltage and footstep counter

`Smart_Piezoelectric_System.ino` is the Arduino sketch supplied by the project team for the prototype. The source has been added as provided; it has not been silently rewritten or represented as independently bench-tested.

## What the sketch does

1. Initializes a 16×2 I²C LCD at address `0x27` and turns on its backlight.
2. Shows `Footstep Power` for two seconds.
3. Reads the voltage-sensor module's analog output on Arduino pin `A0`.
4. Converts the ADC reading to millivolts using `sensorValue × 5000 / 1023`.
5. Increments the step counter when the calculated value rises above `100 mV`, then rearms detection when it falls below `100 mV`.
6. Prints voltage and step count to the Serial Monitor at `9600` baud and updates both LCD rows every 100 ms.

## Hardware/software details present in the code

| Item | Value |
|---|---|
| Board used by project | Arduino Uno R3 (from project report) |
| Analog voltage input | `A0` |
| LCD | 16 columns × 2 rows, I²C |
| LCD I²C address | `0x27` |
| LCD library | `LiquidCrystal_I2C.h` |
| Wire library | `Wire.h` |
| Serial baud rate | `9600` |
| ADC-to-millivolt assumption | 5,000 mV reference and 10-bit ADC range (0–1023) |
| Step threshold | `100` calculated millivolts |
| Loop delay | `100 ms` |

Install a compatible `LiquidCrystal_I2C` library in the Arduino IDE. The exact library fork/version and Arduino IDE version were not supplied.

## Important measurement caveat — verify before relying on displayed voltage

The sketch converts the Arduino ADC pin voltage to a 0–5000 mV value. It does **not** apply a voltage-sensor module's divider multiplier or calibration coefficient. If the blue 0–25 V sensor module is connected to `A0`, the LCD value may represent the module's scaled analog output rather than the actual voltage at the module input. Determine the module's divider ratio, check its output range, and calibrate against a multimeter before treating the LCD reading as the piezo-array or capacitor voltage.

The `5000.0` constant also assumes a 5.000 V ADC reference. The actual Arduino 5 V rail/reference may differ; measure it and calibrate if accurate readings are required. Never allow the Arduino analog input to exceed the board's permitted input range.

## Step-counting behaviour and limitations

- This is threshold-crossing detection, not a dedicated mechanical footstep sensor.
- One event is counted when the calculated voltage becomes **greater than** 100 mV while `stepDetected` is false.
- Detection rearms only when the value becomes **less than** 100 mV. At exactly 100 mV, neither condition changes the state.
- There is no time-based debounce/refractory interval. Piezo ringing or electrical noise may cause multiple counts if the signal falls below and rises above the threshold repeatedly.
- The threshold is a fixed constant and may need calibration for the actual sensor, rectifier, capacitor, and measurement point.
- The LCD's step field reserves six blank characters before printing the count; very large counts can exceed the 16-character display width.

## Pin/wiring notes

- Voltage sensor analog output: `A0` (explicit in source).
- LCD I²C address: `0x27` (explicit in source).
- On a standard Arduino Uno R3, I²C normally uses `SDA/A4` and `SCL/A5`; confirm the actual module wiring and board labels before connecting.
- The sketch does not define LCD power/ground wiring, voltage-sensor supply/ground wiring, or which physical circuit node is being measured. Record these from the actual assembled circuit; do not infer them from wire colours or photographs.

## Suggested validation before future modifications

1. Confirm the LCD address with an I²C scanner if the display does not initialize.
2. Measure the voltage at `A0` and compare it with the raw `analogRead()` value.
3. Verify the voltage-sensor divider ratio and calibrate the displayed source voltage.
4. Test a single press/release and observe whether piezo ringing creates extra counts.
5. Log raw ADC values during testing and tune the threshold from measured data.
6. Keep an untouched copy of this supplied sketch before implementing filtering, debounce, calibration, or energy measurement.
