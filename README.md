# Smart Piezoelectric Footstep Energy Harvesting System

**Group:** B13  
**Project type:** Arduino-based piezoelectric energy harvesting and monitoring prototype  
**Institutional context:** MIST CSE hardware project  
**Status:** Prototype / ongoing development  
**Primary controller:** Arduino Uno R3

This repository is the working technical record for the **Smart Piezoelectric Footstep Energy Harvesting System**. It brings together the original project report, the system diagrams, photographs of the physical prototype, the reported bill of materials, the implementation method, observed limitations, and a roadmap for future engineering work.

> **Important:** This repository documents the design and observations in the submitted Group B13 report and the prototype photographs. It does not claim that every block in the proposed architecture has been fully integrated or validated. The report does not include Arduino source code, a verified pin-by-pin wiring table, measured current/power data, or a complete battery charging schematic. Those are intentionally marked as items to verify rather than guessed.

## Table of contents

- [Project overview](#project-overview)
- [Team](#team)
- [Prototype photographs](#prototype-photographs)
- [System architecture and diagrams](#system-architecture-and-diagrams)
- [How the system is intended to work](#how-the-system-is-intended-to-work)
- [Hardware and bill of materials](#hardware-and-bill-of-materials)
- [Reported test observations](#reported-test-observations)
- [Limitations and engineering challenges](#limitations-and-engineering-challenges)
- [Known ambiguities to resolve](#known-ambiguities-to-resolve)
- [Repository structure](#repository-structure)
- [Development roadmap](#development-roadmap)
- [Safety notes](#safety-notes)
- [References](#references)
- [Original report](#original-report)

## Project overview

The project converts mechanical deformation caused by footsteps into electrical energy using piezoelectric discs. The intended system rectifies the piezoelectric output, filters it, monitors voltage and footstep activity with an Arduino Uno, stores harvested energy in rechargeable cells, and uses a regulated output for small demonstration loads such as an LED and a mini DC fan.

The report describes **four footstep tiles with ten piezoelectric sensors per tile**. Its component table, however, lists **30 piezoelectric discs**. This discrepancy is recorded below and must be resolved against the actual build before the design is treated as final.

### Main objectives

1. Harvest electrical energy from repeated footstep-induced deformation.
2. Convert the piezoelectric AC/pulsed output into a DC form.
3. Observe voltage and count footstep events using an Arduino Uno.
4. Display voltage and step count on a 16×2 I2C LCD.
5. Investigate storing harvested energy and powering low-power demonstration loads.

## Team

| ID | Member |
|---|---|
| 202414069 | Zarin Tasnim |
| 202414081 | Sumaiya Fahmida |
| 202414092 | Fariha Nowshin |
| 202414093 | Mhamuda Shafiq Shamme |

## Prototype photographs

The following photographs show the physical prototype and test arrangement as photographed on 14 December 2026. They are included as build-history evidence; wire colours and apparent connections in a photograph should **not** be treated as a verified schematic.

### Prototype — top view

![Prototype top view](assets/prototype-overview-1.jpg)

### Prototype — test setup and LCD

![Prototype test setup with LCD](assets/prototype-overview-2.jpg)

The second photograph shows the LCD displaying a voltage reading and step counter (at the moment captured, the display reads `Volt: 0mV` and `Steps: 0`). This is a photograph of a test state, not evidence of a validated energy-generation or battery-charging result.

## System architecture and diagrams

The following diagrams are extracted from the original Group B13 report and retained without redesign so that the original proposal remains traceable.

### Original system block diagram and architecture (report, page 2)

![Original system architecture](assets/system-architecture-original.png)

The diagram presents the piezoelectric array, rectification, storage/filtering, voltage sensing, Arduino/LCD monitoring, battery charging, boost conversion, and demonstration loads.

### Original working-flow / final architecture diagram (report, page 6)

![Original working flow](assets/working-flow-original.png)

The report's text workflow is:

```text
Footstep
  → Piezoelectric discs
  → AC voltage generation
  → AC-to-DC conversion
  → Filtering
  → Monitoring and display (voltage sensor → Arduino → LCD)
  + Energy storage and utilization (TP4056 → batteries → boost converter → LED/fan)
```

### Functional subsystems

| Subsystem | Intended role | Reported hardware |
|---|---|---|
| Mechanical input | Deform piezo discs under a footstep | Footstep tiles / mechanical support |
| Energy transducer | Generate electrical pulses | 35 mm piezoelectric ceramic discs |
| Rectification | Convert AC/pulsed output to DC | 1N5819 Schottky diodes arranged as bridge rectifiers |
| Filtering / intermediate storage | Reduce ripple and accumulate charge | 100 µF and 1000 µF capacitors are mentioned in methodology |
| Measurement | Scale and measure DC voltage | 0–25 V voltage detection module |
| Controller and display | Monitor voltage, detect steps, display values | Arduino Uno R3, 16×2 I2C LCD |
| Battery charging / storage | Store energy in rechargeable cells | 18650 Li-ion cells, holders, TP4056 modules |
| Output regulation | Raise battery voltage to the load voltage | MT3608 boost converter |
| Demonstration loads | Show use of stored energy | LED, mini DC fan, USB output |

## How the system is intended to work

1. **Mechanical-to-electrical conversion:** A footstep deforms the piezoelectric discs. Changing mechanical stress produces an electrical output.
2. **Rectification:** The piezoelectric output is AC or pulsed, so a bridge rectifier is used to obtain a unidirectional output.
3. **Filtering:** Capacitors are used to smooth the rectified waveform and temporarily store charge.
4. **Voltage monitoring:** A 0–25 V voltage sensor module scales the measured voltage for the Arduino input. The controller is intended to monitor voltage and detect step events using threshold-based pulse detection.
5. **Energy storage:** The report proposes 18650 Li-ion cells charged through TP4056 modules. The exact safe charging topology for the harvested source still needs validation.
6. **Load supply:** An MT3608 boost converter is placed after the battery in the proposed arrangement to provide a nominal 5 V output for demonstration loads.
7. **User interface:** The Arduino displays the measured voltage and detected step count on a 16×2 I2C LCD.

## Hardware and bill of materials

The table below transcribes the component table in the report. Prices are the reported project-budget figures (currency presumed BDT from the project context; confirm before reuse). The report gives an approximate total of **2700**.

| Component | Model / description in report | Quantity | Reported unit price | Reported total |
|---|---|---:|---:|---:|
| Arduino Uno R3 | Arduino Uno R3 SMD | 1 | 430 | 430 |
| 16×2 LCD + I2C | 16×2 serial LCD module, assembled | 1 | 170 | 170 |
| Piezoelectric discs | 35 mm ceramic elements | 30 | 30 | 900 |
| Bridge rectifier diodes | 1N5819 Schottky, 40 V, 1 A | 16 | 5 | 80 |
| Capacitor | 100 µF, 25 V electrolytic | 1 | 10 | 10 |
| Battery, holder and charger | 18650 2200 mAh Li-ion cells, holders, TP4056 1 A Type-C charging module | Listed as `2+2+2` | — | 210 |
| Loads / accessories | LED, 5 V DC fan, USB port, 220–330 Ω resistor | `1+1+1` | — | 60 |
| Boost converter | MT3608 DC-DC step-up module | 1 | 50 | 50 |
| Miscellaneous | Switch, breadboard, wires, connectors, screws, glue, foam, rubber pads, tile, frame, etc. | — | — | 700 |
| **Total** |  |  |  | **2700** |

**BOM cautions:** The report's methodology also refers to a 1000 µF capacitor, but the BOM table lists only one 100 µF capacitor. The battery line combines cells, holders and charger modules in a compact `2+2+2` quantity notation; the exact count and wiring are unclear. Confirm the physical inventory and charging arrangement before purchasing or wiring replacements.

## Reported test observations

The original report records the following observations:

- The piezoelectric array produced approximately **24–27 V open-circuit** under some test conditions.
- The available current was very low; connecting a load could cause the voltage to fall substantially.
- The rectified piezo output and storage-capacitor voltage differed considerably because the source is intermittent and current-limited, with additional rectification and charging losses.
- Repeated changes in pressure (pressing, releasing, bending) produced a stronger response than constant static pressure.
- A larger capacitor stores more energy at a given voltage but needs more charge / footsteps to reach the same voltage.
- Directly connecting the piezo array to a battery charging module was found unsuitable because the source voltage and current were unstable.

These are qualitative / reported prototype observations. The report does not provide raw measurement logs, calibrated current readings, energy-per-step calculations, or repeatability statistics.

## Limitations and engineering challenges

The report identifies these challenges:

1. **Insufficient deformation on a flat surface:** Discs placed flat without adequate bending produced little or no measurable voltage. The mechanical support was modified to allow slight flexing.
2. **Static pressure does not produce continuous output:** The output is associated with changing stress, not simply maintaining a constant load.
3. **Repeated footstep-like loading is required:** The mechanical arrangement must allow repeated deformation as a person steps on and moves away.
4. **High open-circuit voltage but low current:** A high voltage reading does not imply high usable power; voltage may collapse under load.
5. **Loss between rectified output and capacitor:** Intermittent source behaviour and circuit losses reduce the amount of charge stored.
6. **Capacitor selection trade-off:** Larger capacitance increases stored energy capacity but takes more charge to reach a target voltage.
7. **Rectifier losses:** Diode forward voltage reduces the energy available from a low-power source.
8. **Boost-converter placement:** The report places the MT3608 after the battery, not between the piezo storage capacitor and battery charger. A boost converter cannot create additional power and incurs conversion losses.
9. **Battery charging difficulty:** The piezo array does not provide a stable regulated source suitable for direct connection to a Li-ion charger.
10. **Slow battery charging:** Low available current limits charging power, even when open-circuit voltage appears high.

## Known ambiguities to resolve

These points are deliberately listed as open engineering questions. Do not assume the report has already answered them.

- **Piezo count:** The description says four tiles × ten discs = 40 discs; the BOM says 30; the photographs show an array but do not establish the final count.
- **Series / parallel topology:** Record the actual grouping of discs per tile and the electrical connection between tiles. The original diagrams and photographs are not sufficient to reconstruct every connection confidently.
- **Rectifier topology:** The BOM lists 16 individual 1N5819 diodes. Document whether these form four individual bridge rectifiers, a shared bridge, or another arrangement.
- **Capacitor inventory:** The methodology mentions 100 µF and 1000 µF, while the BOM lists one 100 µF capacitor. Verify actual values, voltage ratings, polarity and placement.
- **Battery arrangement:** Confirm the number of 18650 cells, whether cells are connected in series or parallel, the number of TP4056 modules, and whether each cell is charged independently. Do not infer this from `2+2+2`.
- **Charging interface:** Establish a validated energy-harvesting / charge-conditioning stage between the piezo source and the Li-ion charging module. A TP4056 is a Li-ion CC/CV charger and must receive a suitable regulated input; it is not a piezo energy-harvesting controller.
- **Measurement point:** Specify whether the LCD displays raw piezo voltage, rectified capacitor voltage, battery voltage, or another point. Define the sensor calibration and divider ratio.
- **Step detection:** Document the threshold, debounce / refractory interval, pulse filtering, and how one footstep is distinguished from ringing or multiple piezo pulses.
- **Power performance:** Measure loaded voltage, current, power, energy per step, capacitor charge time, battery charge rate, and load runtime. Open-circuit voltage alone is not a performance metric.
- **Firmware:** The team-supplied Arduino sketch is now included at [`firmware/Smart_Piezoelectric_System.ino`](firmware/Smart_Piezoelectric_System.ino). It reads the voltage-sensor output on A0, displays the calculated millivolts and threshold-based step count on a 16×2 I²C LCD (address 0x27), and sends the same readings to Serial at 9600 baud. See [`firmware/README.md`](firmware/README.md) for the exact behaviour, assumptions, and calibration cautions.

## Repository structure

```text
.
├── README.md
├── assets/
│   ├── prototype-overview-1.jpg
│   ├── prototype-overview-2.jpg
│   ├── system-architecture-original.png
│   └── working-flow-original.png
├── docs/
│   ├── Group-B13-original-report.pdf
│   ├── HARDWARE_NOTES.md
│   ├── TEST_LOG_TEMPLATE.csv
│   └── WIRING_AND_FIRMWARE_CHECKLIST.md
├── firmware/
│   └── README.md
└── .gitignore
```

## Development roadmap

### Phase 1 — Reconstruct and document the current prototype
- [ ] Count and label every piezo disc.
- [ ] Draw a verified schematic from the actual wiring.
- [ ] Record series/parallel groups and rectifier arrangement.
- [ ] Confirm capacitor values and battery/TP4056 inventory.
- [ ] Record Arduino pin assignments and LCD I2C address.
- [x] Add the team-supplied Arduino sketch to `firmware/` (see `firmware/Smart_Piezoelectric_System.ino`).
- [ ] Verify the voltage-sensor divider ratio and calibrate the displayed source voltage.
- [ ] Test threshold behaviour against piezo ringing/noise and decide whether debounce or filtering is needed.

### Phase 2 — Characterize the energy source
- [ ] Measure open-circuit voltage and loaded voltage using a repeatable test.
- [ ] Measure current through a suitable measurement setup.
- [ ] Log capacitor voltage against number of steps and elapsed time.
- [ ] Calculate energy stored: `E = ½ C V²`.
- [ ] Compare energy before and after rectification to estimate losses.
- [ ] Repeat measurements across different applied loads and step conditions.

### Phase 3 — Improve power conditioning and storage
- [ ] Evaluate low-loss rectification suitable for the source.
- [ ] Design a proper energy-harvesting / impedance-matching stage.
- [ ] Validate the charging interface against the cell and charger specifications.
- [ ] Add protection, fusing and safe battery-pack construction as required.
- [ ] Measure actual battery charge current and charge time.

### Phase 4 — Improve monitoring and mechanical reliability
- [ ] Calibrate voltage sensing against a multimeter.
- [ ] Implement and test robust step detection.
- [ ] Log voltage, step count and test conditions over serial.
- [ ] Improve tile support so discs deform consistently without cracking.
- [ ] Test durability over repeated loading cycles.

### Phase 5 — Demonstrate useful output
- [ ] Measure LED/fan current and runtime from the stored energy.
- [ ] Report energy harvested per step and energy delivered to the load.
- [ ] Compare performance across tile configurations.
- [ ] Document reproducible test procedures and results.

## Safety notes

- Piezoelectric discs can generate unexpectedly high-voltage pulses. Avoid touching exposed conductors during impact tests and use appropriately rated measurement equipment.
- Observe capacitor polarity and voltage ratings. Discharge capacitors safely before rewiring.
- Li-ion cells can overheat, vent or catch fire if shorted, overcharged, damaged, mismatched or incorrectly connected. Use suitable protection and a charger configured for the exact cell chemistry and pack topology.
- Do not connect the piezo array directly to a Li-ion cell or assume that a TP4056 alone solves the energy-harvesting problem.
- Do not connect an unverified voltage-sensor output to an Arduino input. Check the module's divider ratio, maximum input rating, common ground and Arduino ADC range first.
- Verify every connection with a multimeter before powering the Arduino or attaching a battery.

## References

The following references are listed in the original Group B13 report:

1. Imanina Zakirah Saifudin; Mohd Izhar A. Bakar, “Development of Floor Tile Power Generating Light Up LED” (IJARCCE, 2026).
2. Karthi Balaji M.; Suraj K., “Development of a Piezoelectric Footstep Power Generation System with Arduino-Based Monitoring” (IJARCCE, 2026).
3. Tengku Azita Tengku Aziz; Muhammad Syamir Subri, “Footstep Power Generation Using Arduino Uno” (AIP Conference Proceedings, 2019).
4. Swati Kolhatkar; Samir Kalambe, “Power Generation from Footsteps by Using Piezoelectric Sensor” (IJISRT, 2023).

Bibliographic details should be verified before citing these works in a formal paper.

## Original report

The complete submitted report is preserved at [`docs/Group-B13-original-report.pdf`](docs/Group-B13-original-report.pdf). The diagrams in `assets/` are extracted from pages 2 and 6 of that report. The original report remains the authoritative source for the project's submitted description and reported observations.
