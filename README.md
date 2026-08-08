# Arduino Traffic Light Simulator

A programmable traffic light control system built with Arduino UNO.

The project simulates a road intersection with a car traffic light and a pedestrian traffic light. The system includes an LCD display, configurable timing and a settings mode.

## Features

- Automatic traffic light sequence
- Car traffic light
- Pedestrian traffic light
- LCD 16x2 status display
- Countdown timer
- Configurable red light duration
- Configurable yellow light duration
- Configurable green light duration
- Settings mode
- Push button control
- Potentiometers for timing configuration
- Wokwi simulation

## Hardware

- Arduino UNO
- 3 LEDs for the car traffic light
- 2 LEDs for the pedestrian traffic light
- LCD 16x2
- Push button
- 4 potentiometers

## Pin Configuration

### Car traffic light

| Component | Arduino |
|---|---|
| Red LED | D9 |
| Yellow LED | D8 |
| Green LED | D7 |

### Pedestrian traffic light

| Component | Arduino |
|---|---|
| Red LED | D6 |
| Green LED | D10 |

### Controls

| Component | Arduino |
|---|---|
| Mode potentiometer | A0 |
| Red time potentiometer | A1 |
| Yellow time potentiometer | A2 |
| Green time potentiometer | A3 |
| Mode button | D13 |

### LCD

| LCD | Arduino |
|---|---|
| RS | D12 |
| E | D11 |
| D4 | D5 |
| D5 | D4 |
| D6 | D3 |
| D7 | D2 |

## Traffic Light Logic

The system uses three main states:

```text
GREEN
  ↓
YELLOW
  ↓
RED
  ↓
GREEN
