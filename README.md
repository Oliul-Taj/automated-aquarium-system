# Automated Aquarium System

A small board that watches the water in a fish tank so you don't have to test it by hand. An Arduino Uno reads water temperature (DS18B20) and pH (PH-4502C probe), averages the readings, and pushes them over an ESP8266 Wi-Fi module to the Blynk phone app. I designed the circuit, made the PCB and wrote the firmware for my ETE 2200 project at RUET.

Built in November–December 2020.

![System setup](images/system-setup.png)

## Hardware
- Arduino Uno
- ESP8266 (AT firmware, talking to the Uno over SoftwareSerial at 9600 baud)
- DS18B20 waterproof temperature probe (1-Wire, pin 7)
- PH-4502C pH module with probe (A0, averaged over 10 samples, calibration offset in code)
- Relay module for switching a pump or heater
- Home-made single-layer PCB

| PCB layout | Etched board | Assembled |
|---|---|---|
| ![](images/pcb-layout.jpg) | ![](images/pcb-etched.jpg) | ![](images/board-assembled.jpg) |

| Bench test | Probes in water |
|---|---|
| ![](images/test-setup.jpg) | ![](images/sensors-in-water.jpg) |

| PCB before soldering | pH scale |
|---|---|
| ![](images/pcb-before-soldering.jpg) | ![](images/ph-chart.png) |

## Repo layout
```
firmware/taj_final/taj_final.ino   Arduino sketch (Blynk + DS18B20 + pH)
docs/Automated-Aquarium-System-report.pdf   course report
docs/system-setup.drawio           block diagram source
images/                            photos and diagrams
```

## Running it
1. Install the Arduino libraries: Blynk (legacy, ESP8266_Lib / BlynkSimpleShieldEsp8266), OneWire, DallasTemperature.
2. Open `firmware/taj_final/taj_final.ino` and fill in your own Blynk auth token and Wi-Fi name and password (they are blank in this repo).
3. Upload to an Uno, wire the ESP8266 to pins 9 (RX) and 8 (TX).

Note: this uses the old Blynk 1.0 app, which has since been shut down. The sensor code still works; the cloud part would need porting to Blynk IoT or another service.
