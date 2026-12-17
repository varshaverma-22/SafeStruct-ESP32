
# SafeStruct — ESP32-Based Multi-Sensor Hazard Monitoring

An embedded hazard monitoring prototype developed as part of a Smart India Hackathon (SIH) team project. SafeStruct integrates multiple sensor inputs with an ESP32 microcontroller to demonstrate threshold-based hazard detection, weighted condition scoring and visual and audible alerts.

## Live Simulation

[Run SafeStruct on Wokwi](https://wokwi.com/projects/444246361033573377)

## Key Features

- Temperature and humidity monitoring using DHT22
- Gas monitoring using an MQ2 sensor model
- Tilt estimation using MPU6050 and I2C communication
- 12-bit ADC acquisition for analog inputs
- Simulated water and electrical hazard inputs
- Weighted condition scoring from 0 to 100
- Priority-based severe hazard detection
- Three-level LED indication and buzzer alerts
- UART serial monitoring and sensor initialization checks

## System Architecture

Sensor Inputs → ESP32 → Condition Scoring → Decision Logic → LED, Buzzer and Serial Monitor

## Circuit Diagram

![Circuit Diagram](results/circuit_diagram.png)

## Components and Pin Configuration

| Component | ESP32 GPIO |
|---|---|
| DHT22 | 15 |
| MQ2 Gas Sensor | 34 |
| Water Hazard Input | 35 |
| Electrical Hazard Input | 32 |
| MPU6050 SDA | 21 |
| MPU6050 SCL | 22 |
| Red LED | 25 |
| Yellow LED | 26 |
| Green LED | 27 |
| Buzzer | 23 |

Two potentiometers represent variable water and electrical hazard inputs in the simulation.

## Working Principle

1. Acquire environmental and acceleration sensor readings.
2. Calculate tilt angles using acceleration data.
3. Apply weighted deductions based on configured thresholds.
4. Calculate the condition score between 0 and 100.
5. Assign NORMAL, CAUTION or DANGER status.
6. Activate the corresponding LED and buzzer.
7. Display readings and warnings on the serial monitor.

A severe hazard overrides the calculated score and immediately selects DANGER during the processing cycle.

## Operating Modes

| Status | LED | Buzzer |
|---|---|---|
| NORMAL | Green | OFF |
| CAUTION | Yellow | OFF |
| DANGER | Red | ON |

## Simulation Results

| Test Case | Condition Score | Observed Status |
|---|---:|---|
| Normal conditions | 100/100 | NORMAL |
| Temperature at 40.1°C | 90/100 | CAUTION |
| Elevated temperature and severe gas input | 60/100 | DANGER |
| Combined gas, water, temperature and tilt hazards | 20/100 | DANGER |

### Normal Condition

![Normal Condition](results/normal_condition.png)

### Caution Condition

![Caution Condition](results/caution_condition.png)

### Danger Condition

![Danger Condition](results/danger_condition.png)

### Tilt Detection and Combined Hazards

![Tilt Detection](results/tilt_detection.png)

## How to Run

1. Open the Wokwi simulation link.
2. Start the simulation.
3. Adjust the sensor values and potentiometers.
4. Observe the LEDs, buzzer and serial monitor.

## Technologies Used

- ESP32
- Embedded C/C++ (Arduino framework)
- ADC and GPIO
- I2C and UART
- Wokwi Simulator

## Project Scope

SafeStruct demonstrates embedded multi-sensor monitoring and rule-based decision-making. The thresholds and weighted score are illustrative prototype parameters, not a certified structural safety assessment.
