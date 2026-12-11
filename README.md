ESP32 Wi-Fi Smart Energy Monitoring System

Rajan Robotics | Project 15 | Vision to Reality

Project Overview

The ESP32 Wi-Fi Smart Energy Monitoring System uses a PZEM-004T V3.0 energy meter to measure electrical parameters and display them through a local Wi-Fi dashboard.

The ESP32 communicates with the PZEM module using UART and displays real-time energy measurements on a mobile-friendly web page.

Features

- AC voltage monitoring
- Current monitoring
- Active power measurement
- Accumulated energy measurement (kWh)
- Frequency monitoring
- Power factor measurement
- ESP32 Wi-Fi access point
- Live web dashboard
- Mobile phone monitoring

Hardware Requirements

- ESP32 DevKit V1
- PZEM-004T V3.0 (100A CT version)
- Compatible current transformer
- Regulated 5V supply for PZEM TTL interface
- Suitable UART level-shifting interface
- Properly rated electrical enclosure and protection
- Wires and connectors appropriate to the installation

Pin Connections

PZEM Pin| ESP32 Connection
5V| Regulated 5V
GND| GND
TX| GPIO16 (RX2), through level shifting
RX| GPIO17 (TX2), through level shifting

The ESP32 uses UART2 for communication.

Required Arduino Libraries

Install the following library through Arduino IDE Library Manager:

PZEM-004T-v30 by mandulaj.

The library repository is available here:

https://github.com/mandulaj/PZEM-004T-v30

Wi-Fi Dashboard

ESP32 creates a Wi-Fi access point.

- SSID: "Rajan_Robotics"
- Password: "RR123456"
- Dashboard: "http://192.168.4.1"

No internet connection is required.

Measurements Displayed

Parameter| Unit
Voltage| V
Current| A
Active Power| W
Energy| kWh
Frequency| Hz
Power Factor| PF

Working Principle

1. PZEM-004T measures the electrical parameters.
2. ESP32 receives measurement data through UART.
3. ESP32 processes the readings.
4. The ESP32 hosts a local Wi-Fi web server.
5. A mobile phone connects to the ESP32 access point.
6. The dashboard displays the latest measurements.

Arduino IDE Setup

1. Install the ESP32 board package.
2. Select ESP32 Dev Module.
3. Install the PZEM-004T-v30 library.
4. Open "ESP32_Smart_Energy_Monitor.ino".
5. Upload the program.
6. Open Serial Monitor at 115200 baud.
7. Connect your phone to "Rajan_Robotics".
8. Open "http://192.168.4.1".

Repository Structure

ESP32-WiFi-Smart-Energy-Monitoring-System/
│
├── ESP32_Smart_Energy_Monitor.ino
├── ESP32_Smart_Energy_Monitor.png
└── README.md

Learning Outcomes

- UART communication with ESP32
- Modbus-based energy meter interfacing
- Electrical parameter monitoring
- Wi-Fi access point configuration
- ESP32 web server development
- Real-time IoT dashboards

Safety Precautions

WARNING: This project involves potentially lethal AC mains voltage.

- Mains-side wiring must be performed by a qualified electrician.
- Use a properly rated enclosure, fuse and protective equipment.
- Never handle exposed live terminals.
- Keep the low-voltage ESP32 circuit physically separated from mains wiring.
- Do not connect mains voltage to an ESP32 GPIO or breadboard.
- Use the correct CT model and current rating.
- Do not use this educational prototype as a certified billing meter or electrical protection device.

Applications

- Home energy monitoring
- Laboratory energy measurement
- Electrical load analysis
- Educational IoT demonstrations
- Energy awareness projects

![ESP32 Smart Energy Monitoring System - Rajan Robotics](ESP32_Smart_Energy_Monitor_Rajan_Robotics.png)

Rajan Robotics – Vision to Reality!
