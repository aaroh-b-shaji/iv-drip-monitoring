# IV Drip Monitoring System

An IoT-based IV Drip Monitoring System using ESP32, HX711 load cell, IR sensor and Blynk platform.

## 📌 Project Overview

The IV Drip Monitoring System is designed to monitor the remaining fluid level in an IV bottle and detect interruptions in the fluid flow.

The system uses an ESP32 microcontroller to process sensor readings and send real-time monitoring information and alerts through the Blynk IoT platform.

## 🎯 Objectives

- Monitor the remaining IV fluid using a load cell.
- Detect individual IV drops using an IR sensor.
- Identify flow interruptions.
- Generate alerts when the IV fluid level becomes critically low.
- Provide an emergency notification using a panic button.
- Enable remote monitoring through the Blynk application.

## 🛠️ Hardware Components

- ESP32 Development Board
- HX711 Load Cell Amplifier
- Load Cell
- IR Sensor
- Buzzer
- Green LED
- Red LED
- Emergency Panic Button
- IV Fluid Bottle

## 💻 Software Requirements

- Arduino IDE
- ESP32 Board Package
- HX711 Library
- Blynk IoT Platform
- Wi-Fi Connectivity

## ⚙️ Pin Configuration

| Component | ESP32 GPIO |
|---|---|
| HX711 DT | GPIO 4 |
| HX711 SCK | GPIO 5 |
| IR Sensor | GPIO 18 |
| Buzzer | GPIO 19 |
| Panic Button | GPIO 21 |
| Green LED | GPIO 22 |
| Red LED | GPIO 23 |

## 🔍 Working Principle

1. The load cell measures the weight of the IV bottle through the HX711 module.
2. The IR sensor detects falling drops and maintains a drop count.
3. The ESP32 processes the sensor readings.
4. When the IV fluid weight falls below the configured threshold, a low-fluid alert is generated.
5. If no drop is detected within the configured time, a flow interruption alert is generated.
6. The panic button allows an emergency alert to be triggered.
7. Sensor information and notifications are communicated through the Blynk IoT platform.

## 🚨 Alert Features

- Low IV Fluid Level Alert
- IV Flow Stopped Alert
- Emergency Panic Alert
- Buzzer and LED Indication
- Remote Blynk Notifications

## 📊 Blynk Monitoring

The system uses Blynk virtual pins:

- V0 – IV Bottle Weight
- V1 – Drop Count

## 📁 Repository Structure

```text
iv-drip-monitoring/
│
├── README.md
└── iv_drip_monitoring.ino
```

## 🔮 Future Improvements

- Improved sensor calibration and accuracy.
- Enhanced monitoring dashboard.
- Historical data logging.
- Improved alert management.

## 👨‍💻 Project Status

Academic IoT and Embedded Systems Project.

## 📸 Project Prototype

The developed prototype of the IoT-based IV Drip
Monitoring System using ESP32, HX711 and IR sensor.

![IV Drip Monitoring Prototype](iv-drip-monitoring-prototype.webp.jpeg)

## 🏗️ System Architecture

```mermaid
flowchart TD
    A[IV Drip Monitoring System] --> B[ESP32]

    B --> C[HX711 and Load Cell]
    B --> D[IR Drop Sensor]
    B --> E[Panic Button]

    C --> F[ESP32 Processing]
    D --> F
    E --> F

    F --> G[Buzzer]
    F --> H[Green LED]
    F --> I[Red LED]

    F --> J[WiFi]
    J --> K[Blynk IoT Cloud]
    K --> L[Mobile Monitoring]
```
---

**Note:** This project is developed as an academic prototype and is not intended to replace certified medical monitoring equipment.
