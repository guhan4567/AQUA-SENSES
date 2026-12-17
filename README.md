# AQUA-SENSES
Smart Urban Drainage and Water Quality Monitoring System
# 🌊 AQUA-SENSE
## Smart Urban Drainage and Water Quality Monitoring System

### 📌 Introduction
AQUA-SENSE is an IoT-based smart urban drainage monitoring system developed to monitor drainage water levels, detect rainfall, identify possible blockages, and estimate water quality.

The system uses an ESP32 microcontroller connected to ultrasonic sensors, a rain sensor, and a TDS sensor. It processes real-time sensor data and provides alerts through a buzzer, OLED display, and mobile-friendly web dashboard.

### 🎯 Objectives
- Monitor water levels at two drainage points.
- Detect possible drainage blockages.
- Identify rainfall conditions.
- Estimate dissolved solids in water.
- Identify potential flooding conditions.
- Provide real-time monitoring and early warnings.

### 🛠️ Hardware Components
1. ESP32 DevKit V1
2. HC-SR04 Ultrasonic Sensors – 2
3. Rain Sensor LM393 – 1
4. TDS Sensor Module – 1
5. OLED Display 0.96 inch – 1
6. Buzzer – 1
7. Breadboard and Jumper Wires

### 💻 Software Requirements
- Arduino IDE
- Embedded C/C++
- HTML
- CSS
- JavaScript
- ESP32 Wi-Fi Libraries
- Adafruit GFX Library
- Adafruit SSD1306 Library

### ⚙️ Working Principle
1. Ultrasonic sensors measure the distance between the sensor and water surface.
2. ESP32 calculates water level percentages.
3. The rain sensor detects rainfall.
4. The TDS sensor estimates dissolved solids in water.
5. Sensor readings are processed by ESP32.
6. The system classifies drainage conditions.
7. OLED displays real-time readings.
8. A web dashboard displays sensor information through Wi-Fi.
9. The buzzer generates alerts during critical conditions.

### 🚦 Monitoring Conditions
- NORMAL
- WARNING
- POSSIBLE BLOCKAGE
- CRITICAL FLOOD
- WATER QUALITY ALERT
- SENSOR ERROR

### 📱 IoT Dashboard
The ESP32 creates its own Wi-Fi hotspot.

**Wi-Fi SSID:** DRAIN-TWIN-AI  
**Password:** drain1234  
**Dashboard IP:** 192.168.4.1

Connect a mobile phone to the ESP32 hotspot and open the IP address in a browser.

### 🔌 Pin Connections

| Component | ESP32 GPIO |
|---|---|
| Ultrasonic 1 TRIG | GPIO 5 |
| Ultrasonic 1 ECHO | GPIO 18 |
| Ultrasonic 2 TRIG | GPIO 19 |
| Ultrasonic 2 ECHO | GPIO 23 |
| Rain Sensor | GPIO 27 |
| Buzzer | GPIO 26 |
| TDS Sensor | GPIO 34 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |

### 🌍 Sustainable Development Goals
- SDG 6 – Clean Water and Sanitation
- SDG 11 – Sustainable Cities and Communities
- SDG 13 – Climate Action

### 🚀 Future Enhancements
- AI-based flood prediction.
- Cloud-based data storage.
- GPS-based drainage monitoring.
- Mobile application integration.
- SMS notification system.
- Turbidity sensor integration.

### 📊 Expected Outcome
AQUA-SENSE aims to provide continuous drainage monitoring, early identification of potential flooding, possible blockage detection, and water quality estimation through an IoT-based monitoring platform.

### 👨‍💻 Project Information
**Project Name:** AQUA-SENSE  
**Domain:** IoT and Embedded Systems  
**Controller:** ESP32 DevKit V1  
**Platform:** Arduino IDE

---
*Smart Monitoring Today for Safer Cities Tomorrow.* 🌱
