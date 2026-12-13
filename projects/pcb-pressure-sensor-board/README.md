# Pressure & Temperature Sensor PCB — Insenso Breakout Board

**Electronics | PCB Design | Microsystems | Embedded Systems | Sensor Calibration**

A breakout board for a bare-die piezoresistive pressure sensor (Insenso IPD40–42 series) with an NTC temperature sensor. The board was designed from scratch in Target3001! (using the sensor library part provided by the professor), printed with conductive silver ink on a Voltera V-One PCB printer, and assembled by hand. The sensors were then read with an Arduino Due, calibrated at room conditions, and tested.

![Sensor board connected to the Arduino Due](photos/sensor-board-arduino-due.jpeg)

---

## Overview

This project was part of the PCB printer lab of the course *Microsystems and Semiconductor Technologies* at Hochschule Harz. The goal was to go through the whole prototyping chain of a small sensor board:

1. **Design** the schematic and the layout in Target3001!
2. **Print** the traces with silver ink on an FR4 board using the Voltera V-One.
3. **Assemble** the SMD components with solder paste and reflow.
4. **Connect** the bare sensor die to the board by gold wire bonding.
5. **Program** an Arduino Due to read, calibrate and display pressure and temperature.

Our own board was printed and fully assembled except for the sensor die: there was not enough lab time left for the wire bonding. The measurements were therefore done with an already finished board with the same sensor.

---

## The Sensor

The Insenso IPD40–42 is a **bare silicon die** (no package, no legs). A thin silicon membrane carries four piezoresistors connected as a **Wheatstone bridge**. When pressure bends the membrane, the bridge becomes unbalanced and a small differential voltage appears between +Vout and −Vout, proportional to the pressure.

| Parameter | Value |
|---|---|
| Measuring principle | Piezoresistive Wheatstone bridge, glass backplate |
| Bridge resistance | 3.1–6.0 kΩ |
| Supply voltage | typ. 5 V, max. 12 V (used here: 3.3 V) |
| Full scale output | typ. 100 mV at 5 V (≈ 66 mV at 3.3 V) |
| Offset | 0 ± 25 mV at 5 V |
| Non-linearity | ± 0.5 % FSS |
| Bond pads | 1: −Vout, 2: +Vsupply, 3: +Vout, 4/5: −Vsupply |

Datasheet: [Insenso GmbH](https://www.insenso.de) — *DS_IPD40-42_EN, Rev. B*

---

## Components

| Ref. | Part | Value / package | Function |
|---|---|---|---|
| IC1 | Insenso IPD4x pressure sense die | bare die, 5 bond pads | Pressure sensor (Wheatstone bridge) |
| R3 | TDK B57621-C102-J62 | NTC 1 kΩ, 1206 | Temperature sensor (B = 3450 K) |
| R2 | Resistor | 1 kΩ, 1206 | Fixed resistor of the NTC voltage divider |
| R1 | Resistor | 220 Ω, 1206 | LED current limiting |
| D1 | Kingbright KP-2012MGC | green LED, 0805 | Power indicator |
| K2 | Socket header | 1 × 9, 2.54 mm | Supply and signals to the microcontroller |

---

## PCB Design in Target3001!

The schematic contains three circuits between VCC and GND: the sensor bridge, the NTC voltage divider and the power LED. All signals are routed to the 9-pin connector K2.

| Schematic | Layout |
|---|---|
| ![Schematic](photos/target3001-schematic.jpg) | ![Layout](photos/target3001-layout.jpg) |

**Connector K2 pin assignment**

| K2 pin | Net | Connected to |
|---|---|---|
| 1 | VCC (+3.3 V) | IC1 pin 2, R1, R2 |
| 3, 4 | GND | IC1 pins 4/5, NTC R3, LED D1 |
| 7 | +Vout | IC1 pin 3 |
| 8 | −Vout | IC1 pin 1 |
| 9 | Temperature signal | Node between R2 and R3 |
| 2, 5, 6 | – | Not connected |

**Layout decisions**

- 1206 SMD footprints for the resistors and the NTC, 0805 for the LED.
- A special footprint for the sensor die: a free area for the die plus five narrow bond pads where the gold wires end.
- All traces routed on **one side without vias**, so the board can be printed in a single layer.
- Wide traces with generous clearance, because printed silver ink is less precise than etched copper.
- Exported as Gerber files (CAM / XGerber) for the Voltera software.

The original design file is in [`target3001/`](target3001/).

---

## Fabrication with the Voltera V-One

The traces were printed with silver conductive ink and baked on the heated bed. Solder paste was then dispensed on the pads, the components were placed with tweezers and soldered by reflow. The through-hole pads of the connector were drilled with the Voltera drill program.

| Printing the traces | Drilling the connector pads |
|---|---|
| ![Printing](photos/pcb-printing-voltera.jpeg) | ![Drilling](photos/pcb-drilling-voltera.jpeg) |

---

## Gold Wire Bonding

A bare die cannot be soldered. Its bond pads are connected to the board by **thermosonic gold wire bonding**: a thin gold wire is welded first to the die pad and then to the board pad using pressure, heat and ultrasonic energy, under a microscope.

| Wire bonder | Bonding tool above the board | Gold wire |
|---|---|---|
| ![Wire bonding](photos/wire-bonding.jpeg) | ![Close-up](photos/wire-bonding-close-up.jpeg) | ![Gold wire](photos/gold-bonding-wire.jpeg) |

---

## Test Setup with the Arduino Due

The Arduino Due works with 3.3 V logic and its analog inputs must not exceed 3.3 V, so the board is supplied from the **3.3 V pin**. The pressure is measured as the difference of the two bridge outputs (A0 − A1) with the 12-bit ADC (0.806 mV per step).

| Arduino Due | Sensor board | Signal |
|---|---|---|
| 3.3V | K2-1 | +Vsupply |
| GND | K2-3/4 | −Vsupply |
| A0 | K2-7 | +Vout (bridge) |
| A1 | K2-8 | −Vout (bridge) |
| A2 | K2-9 | NTC divider node |

![Connection diagram](photos/connection-diagram.png)

---

## Program and Calibration

The sketch [`code/sensor_pcb_due.ino`](code/sensor_pcb_due.ino) averages 256 ADC samples per input every 0.5 s and prints three values: the bridge voltage A0 − A1 (mV), the pressure (kPa) and the temperature (°C). The values can be followed in the Serial Plotter of the Arduino IDE. Sending `c` in the Serial Monitor resets the pressure reference.

Since the datasheet only gives typical values, both sensors use a **one-point calibration** at room conditions.

**Pressure** — reference: room pressure of 103 kPa. The sensitivity comes from the typical full scale output, scaled to the 3.3 V supply for a 1 bar range:

```
S = 100 mV · (3.3 V / 5 V) / 100 kPa = 0.66 mV/kPa
P = 103 kPa + (ΔV − ΔV_ref) / S
```

**Temperature** — reference: 3.244 V at A2 = 23 °C (room temperature). The NTC follows the Beta equation (R25 = 1 kΩ, B = 3450 K):

```
R_NTC(23 °C) = 1000 Ω · exp[3450 K · (1/296.15 K − 1/298.15 K)] ≈ 1081 Ω
R_s          = 1081 Ω · (3.3 V − 3.244 V) / 3.244 V ≈ 18.7 Ω
R_NTC        = R_s · V / (3.3 V − V)
1/T          = 1/298.15 K + (1/B) · ln(R_NTC / 1000 Ω)
```

---

## Results

| Pressure: pressing the sensor | Temperature: blowing cold air |
|---|---|
| ![Pressure test](photos/plot-pressure-test-1.png) | ![Temperature test](photos/plot-temperature-cold-air.png) |

- **Pressure:** at rest the reading stays around 103–104 kPa. Pressing the sensor with a finger raises it to **112.5 kPa**, and it returns close to the reference when released. A second test gave a peak of 108.5 kPa ([plot](photos/plot-pressure-test-2.png)).
- **Temperature:** at rest the reading is stable between 23.45 and 23.75 °C ([plot](photos/plot-temperature-at-rest.png)). Blowing cold air on the sensor drops it to **22.45 °C** within about a second, followed by a slow recovery towards room temperature ([photo](photos/test-blowing-cold-air.jpg)).

---

## Engineering Challenges and Solutions

### 1. Very small sensor signal
At 3.3 V the bridge delivers only about 66 mV at full scale, while one ADC step of the Due is 0.806 mV (≈ 1.2 kPa).

**Solution:** averaging of 256 samples per reading and a discarded first conversion after each channel change to reduce noise.

### 2. Unknown behaviour of the test board
The first readings gave unrealistic values (for example −51 °C), because the assumed circuit and pin assignment did not match the board.

**Solution:** a diagnostic mode that printed the raw voltage of every input. With it, the signals were identified and the readings calibrated against known room conditions.

### 3. Bare-die sensor
The sensor die cannot be soldered and needs a footprint with dedicated bond pads.

**Solution:** a custom footprint for wire bonding in the layout. The bonding itself could not be completed on our board within the lab time.

---

## Limitations and Next Steps

- A **second calibration point** (known overpressure or vacuum) would fix the slope; the datasheet allows ±50 % variation of the full scale output.
- An external ADC with gain (HX711 / ADS1115) or an instrumentation amplifier would greatly improve the pressure resolution.
- The NTC next to the sensor could be used to compensate the temperature drift of the bridge.
- Finish our own board by wire bonding the sensor die.

---

## Repository Structure

```
pcb-pressure-sensor-board/
├── README.md
├── code/            Arduino Due sketch
├── final-report/    Lab report (PDF)
├── photos/          Design, fabrication and test photos
└── target3001/      Target3001! design file
```

---

## Technologies and Engineering Skills

- **PCB Design:** Target3001! (schematic, layout, Gerber export)
- **Rapid Prototyping:** Voltera V-One, conductive silver ink, drilling
- **Assembly:** SMD solder paste dispensing and reflow soldering
- **Microsystems:** Bare-die sensors, thermosonic gold wire bonding
- **Sensors:** Piezoresistive Wheatstone bridge, NTC thermistor (Beta equation)
- **Embedded Systems:** Arduino Due (SAM3X, 12-bit ADC), C/C++
- **Measurement:** Signal averaging, one-point calibration, debugging with raw ADC data

---

## Project Information

Course: Microsystems and Semiconductor Technologies

Institution: Hochschule Harz, Department of Automation and Computer Science
Date: December 2026

Developed by:
- José Pablo Rodríguez Pinal
- Sindhu Kempegowda
