# Soil Dryness Intelligence & Automated Irrigation System

**Course:** CSE382.6 - Introduction To Embedded System Lab  
**Course Title:** Computer Science & Engineering  
**Faculty:** Md. Julkar Naim Joy  
**Institution:** Southeast University  
**Submission Date:** 26 January 2026  

## Project Overview

This project presents an intelligent irrigation system that combines **reactive** (immediate) and **proactive** (predictive) watering strategies to optimize water usage and plant health. The system uses Arduino Uno with soil moisture sensors, DHT11 temperature/humidity sensor, and LDR light sensor to monitor environmental conditions and control two solenoid valves through a 2-channel relay module.

## Key Features

- Dual-zone irrigation system (2 plant tubs)
- Proactive watering based on soil drying rate analysis
- Reactive watering when soil moisture falls below threshold
- Real-time monitoring via Serial Monitor and I2C LCD display
- Non-blocking relay control using millis() for parallel operation
- Scalable for small-scale agriculture and greenhouse applications

## Components Used

| Component | Quantity | Purpose |
|-----------|----------|---------|
| Arduino Uno | 1 | Main controller |
| Soil Moisture Sensor v1.2 | 2 | Measure soil moisture (A0, A1) |
| DHT11 Sensor | 1 | Measure temperature & humidity (Pin 2) |
| LDR Sensor | 1 | Detect light intensity (Pin 3) |
| I2C LCD Display (16×2) | 1 | Display system status |
| 2-Channel Relay Module | 1 | Control solenoid valves |
| Solenoid Valve (12V DC) | 2 | Control water flow paths |
| 12V DC Power Adapter | 1 | Power solenoids |
| Breadboard | 1 | Circuit prototyping |
| Jumper Wires | As required | Connections |
| Resistors | As required | Sensor interfacing |
| USB Cable | 1 | Program Arduino |

## Code Structure

### Pin Definitions
- Soil sensors: A0, A1
- LDR: Pin 3
- DHT11: Pin 2 (DHT11 type)
- Relay valves: Pin 8, Pin 9 (LOW-level triggered)

### Libraries
- LiquidCrystal_I2C → LCD display
- DHT → Temperature and humidity
- Wire → I2C communication

### Key Functions
- `readSoil(pin)`: Reads analog soil moisture value and converts to percentage (0-100%)
- `setup()`: Initializes sensors, LCD, and sets relay default OFF state
- `loop()`: Continuously reads sensors, applies reactive logic immediately, and proactive logic at fixed intervals (10 minutes)
- Relay control uses non-blocking timing with millis() to prevent overlapping operations

## System Operation

1. **Reactive Watering**: Activates immediately when soil moisture drops below 40% threshold
2. **Proactive Watering**: Predicts future dryness by analyzing drying rate; waters before critical dryness
3. **Multi-Zone Control**: Each tub has independent sensor and valve; both can water simultaneously
4. **Non-blocking Operation**: Uses millis() instead of delay() for parallel valve control

## Results & Observations

- System correctly activates watering when soil is dry
- Predictive watering occurs when drying rate exceeds threshold
- Both tubs can water at the same time
- Serial Monitor provides clear system diagnostics
- LCD shows real-time watering status

## Applications

- Smart home gardening
- Small-scale farming
- Greenhouse automation
- Academic embedded systems demonstration
- Research on irrigation optimization

## Limitations

- Sensor accuracy affected by soil type
- No IoT/cloud integration
- Fixed thresholds (manual tuning required)
- Demonstration-scale implementation

## Future Enhancements

- IoT-based mobile monitoring
- Data logging & analytics
- Automatic pump integration
- Weather API integration
- Expansion to more zones
- Machine learning-based prediction

## Project Photographs

[See project-photo.jpg for system setup]

## Block Diagram

[See block-diagram.svg for system architecture diagram]

## Code

The complete Arduino code is available in `main.ino`.