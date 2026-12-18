# Smart-Saline-Monitoring-System
IoT Based Automatic IV Saline Level Monitoring System
Smart Saline Monitoring System

Project Overview

Smart Saline Monitoring System is an IoT-based prototype designed to monitor the weight of an IV saline bag and provide alerts when the measured weight falls below a predefined threshold.

Objectives

- Monitor saline bag weight continuously.
- Identify low-weight conditions.
- Provide buzzer and LED alerts.
- Display monitoring information through a web interface.

Hardware Components

- ESP32 Development Board
- Load Cell
- HX711 Amplifier Module
- Buzzer
- LED
- Connecting Wires

Software Requirements

- Arduino IDE
- ESP32 Board Package
- HX711 Library
- Wi-Fi Network

Working Principle

1. The load cell measures the saline bag weight.
2. The HX711 module sends measurement data to ESP32.
3. ESP32 processes the readings.
4. When the weight falls below the configured threshold, the buzzer and LED are activated.
5. A web interface displays the current weight and status.

Technologies Used

- Embedded C++
- ESP32
- IoT
- Wi-Fi
- Sensor-based Monitoring

Project Status

Prototype development – hardware testing and calibration pending.

Disclaimer

This project is an educational prototype and is not intended for clinical use or as a replacement for medical monitoring equipment.
