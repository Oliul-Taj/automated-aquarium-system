# Automated Aquarium System

![MCU](https://img.shields.io/badge/MCU-Arduino%20Uno%20%2B%20ESP8266-00979D?logo=arduino&logoColor=white)
![Sensors](https://img.shields.io/badge/Sensors-DS18B20%20%7C%20PH--4502C-2e7d32)
![Course](https://img.shields.io/badge/RUET-ETE%202200%20(2020)-0a66c2)

A compact water-quality monitor for fish tanks that removes manual testing. An Arduino Uno reads water temperature (DS18B20) and pH (PH-4502C), averages the readings, and sends them over an ESP8266 Wi-Fi module to the Blynk mobile app. I designed the circuit, etched the single-layer PCB, and wrote the firmware for my ETE 2200 project at RUET.

Built in November–December 2020.

<p align="center">
  <img src="images/system-setup.png" width="760" alt="Automated Aquarium System setup diagram">
</p>

## Status and comparison

- **Status:** Completed hardware and firmware prototype (ETE 2200, 2020); not deployed as a public service.
- **Collaboration:** Collaboration is invited — open an issue or pull request, or reach out via my [GitHub profile](https://github.com/Oliul-Taj).
- **Comparison:** Compared to Raspberry Pi-based controllers like [reef-pi](https://reef-pi.github.io/), this build monitors temperature (DS18B20) and pH (PH-4502C) on a single-layer DIY PCB using an Arduino Uno + ESP8266 and Blynk, keeping hardware minimal at the cost of no built-in dosing or relay automation.

## Hardware
- Arduino Uno
- ESP8266 (AT firmware, communicating over `SoftwareSerial` at 9600 baud)
- DS18B20 waterproof temperature probe (1-Wire, pin 7)
- PH-4502C pH module and probe (A0, averaged over 10 samples, calibration offset in code)
- Relay module for switching a pump or heater
- Home-etched single-layer PCB

## Build photos and test setup
| PCB layout | Etched board | Assembled board |
|---|---|---|
| ![](images/pcb-layout.jpg) | ![](images/pcb-etched.jpg) | ![](images/board-assembled.jpg) |

| Bench test | Probes in water |
|---|---|
| ![](images/test-setup.jpg) | ![](images/sensors-in-water.jpg) |

| PCB before soldering | pH reference chart |
|---|---|
| ![](images/pcb-before-soldering.jpg) | ![](images/ph-chart.png) |

## Running it
1. Install the Arduino libraries: **Blynk** (legacy `ESP8266_Lib` / `BlynkSimpleShieldEsp8266`), **OneWire**, and **DallasTemperature**.
2. Open `firmware/aquarium_monitor/aquarium_monitor.ino` and enter your own Blynk auth token and Wi-Fi credentials (left blank in this repo).
3. Upload to an Arduino Uno and wire the ESP8266 to pins 9 (RX) and 8 (TX).

> Note: this firmware targets the legacy Blynk 1.0 app, which has since been retired. The sensor reading code still works; the cloud reporting part would need porting to Blynk IoT or another service.

The sketch uses the legacy Blynk library 0.6.1 (`ESP8266_Lib` and `BlynkSimpleShieldEsp8266`), OneWire and DallasTemperature.

## Compile check

With [PlatformIO](https://platformio.org/) installed:

```bash
bash tools/fetch_blynk_legacy.sh   # downloads Blynk 0.6.1 into lib/ (not stored in the repository)
pio run                           # builds for Arduino Uno
```

The PlatformIO registry only has Blynk 1.x, which no longer includes the legacy shield headers, so the 0.6.1 release is downloaded separately.

## Documentation
- [Automated Aquarium System course report (PDF)](docs/Automated-Aquarium-System-report.pdf)
- [System block diagram source (draw.io)](docs/system-setup.drawio)

## Repository structure
```text
├── docs/
│   ├── Automated-Aquarium-System-report.pdf
│   └── system-setup.drawio
├── firmware/
│   └── aquarium_monitor/aquarium_monitor.ino  # Arduino sketch (Blynk + DS18B20 + pH)
├── images/                      # Setup diagram, PCB stages, bench test & pH chart
├── LICENSE
├── tools/
│   └── fetch_blynk_legacy.sh    # Downloads the legacy Blynk 0.6.1 libraries
├── platformio.ini               # Compile check
└── README.md
```
