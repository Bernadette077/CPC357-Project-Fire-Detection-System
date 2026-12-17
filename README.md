<div align="center">

# 🔥 FireAlert
### Smart Residential Fire Detection System (CPC357 Project)

*Multi-sensor fire detection with real-time cloud alerting and GPS geolocation tracking.*

![Platform](https://img.shields.io/badge/Hardware-Maker%20Feather%20AIoT%20S3-orange?style=flat-square)
![Cloud](https://img.shields.io/badge/Database-Firebase%20Realtime%20DB-FFCA28?style=flat-square&logo=firebase&logoColor=black)
![IDE](https://img.shields.io/badge/Firmware-Arduino%20IDE%20(ESP32--S3)-00979D?style=flat-square&logo=arduino&logoColor=white)
![Web](https://img.shields.io/badge/Dashboard-HTML%20%7C%20Chart.js%20%7C%20Leaflet.js-blue?style=flat-square)

</div>

---

## 👥 Group Members

| No. | Name | Student ID |
| :-: | :--- | :---: |
| 1 | Bernadette Lee Pei Chen | 163517 |
| 2 | Nur Asma Mardhiah binti Roszi | 162175 |

---

## 📖 Project Overview

The **FireAlert Smart Residential Fire Detection System** integrates multi-sensor fire detection with real-time cloud alerting and geolocation tracking. The system evaluates environmental hazards using multiple sensors and provides immediate auditory and visual alerts while publishing emergency telemetry to a cloud-based dashboard. The solution is powered by the **Maker Feather AIoT S3** and **Firebase Realtime Database** for continuous remote monitoring.

---

## ✨ Features

### 1. Fire and Environmental Monitoring

The system continuously monitors the environment using multiple sensors including a **5-Channel Flame Sensor**, **MQ-5 Gas Sensor**, and **DHT11 Temperature & Humidity Sensor**. A multi-sensor decision logic is applied to reduce false alarms and classify fire risk levels:

| Status | Condition | Alert Response |
| :--- | :--- | :--- |
| 🟢 **Safe Status** | No fire or gas leak detected. | LEDs and buzzer remain inactive. |
| 🟡 **Warning Status** | Moderate fire risk detected. | The yellow LED pulses and the buzzer emits a low-frequency alert. |
| 🔴 **Danger Status** | High fire risk confirmed. | The red LED lights up and the buzzer emits a high-frequency siren. |

<p align="center">
  <img width="80%" alt="Fire and Environmental Monitoring" src="https://github.com/user-attachments/assets/9a71ca01-f01c-4f22-b14e-89ecf9c975dc" />
  <br>
  <em>Testing flame detection and LED/buzzer alert responses using the Maker Feather AIoT S3 and 5-channel flame sensor.</em>
</p>

### 2. IoT Communication and Remote Alerting

When a **Danger** state is triggered, the system packages all sensor readings, motion detection status, and GPS coordinates into a single data packet and transmits it to the cloud.

* **User Notification:** Real-time fire alerts and sensor data are displayed on the monitoring dashboard.
* **SOS Emergency Alert:** GPS coordinates are published to a web-based map, enabling emergency responders to identify the exact fire location.

<p align="center">
  <img width="80%" alt="IoT Communication and Remote Alerting" src="https://github.com/user-attachments/assets/c6e88560-a008-4c9e-b4c2-a77a971b597b" />
  <br>
  <em>Cloud alerting workflow displaying real-time danger notifications and GPS location tracking for emergency response.</em>
</p>

### 3. Data Monitoring and Analysis

* **Real-Time Visualization:** Live telemetry for temperature, humidity, smoke concentration, motion status, and flame sensor states.
* **False Alarm Mitigation:** A fire alert is escalated to **Danger** only when temperature, smoke concentration, and multiple flame sensors are triggered simultaneously.

<p align="center">
  <img width="80%" alt="Data Monitoring and Analysis" src="https://github.com/user-attachments/assets/c22ec8d5-2393-4a78-9d3c-8a8239386d70" />
  <br>
  <em>Live web dashboard visualizing sensor telemetry, fire risk status, and historical incident data.</em>
</p>

---

## 🏗️ System Architecture Overview

The FireAlert system follows a layered IoT architecture:

```text
[Sensing Layer]         → Flame, gas, temperature, humidity, motion, and GPS sensors
       ↓
[Edge Processing Layer] → Maker Feather AIoT S3 processes sensor data & determines fire severity
       ↓
[Cloud Layer]           → Firebase Realtime Database stores live telemetry & incident history
       ↓
[Application Layer]     → Web dashboard visualizes data, maps GPS location & triggers alerts

````
---

## 🧰 Hardware Components

| Category | Components |
| :--- | :--- |
| **Microcontroller** | • Maker Feather AIoT S3 |
| **Sensors & Modules** | • 5-Channel Flame Sensor<br>• MQ-5 Gas / Smoke Sensor<br>• DHT11 Temperature & Humidity Sensor<br>• PIR Motion Sensor<br>• GPS Module (NEO-6M or equivalent)<br>• Piezo Buzzer<br>• Red LED (Danger Indicator)<br>• Yellow LED (Warning Indicator)<br>• Breadboard and jumper wires<br>• 220Ω resistors |

---

## 📌 Pin Configuration

| Component | Pin |
| :--- | :---: |
| Flame Sensors (S1–S5) | `A0`, `A1`, `A2`, `A3`, `A5` |
| MQ-5 Gas Sensor | `A6` |
| PIR Motion Sensor | `GPIO 42` |
| DHT11 Sensor | `GPIO 4` |
| GPS RX | `GPIO 16` |
| GPS TX | `GPIO 15` |
| Buzzer | `A7` |
| Red LED | `GPIO 21` |
| Yellow LED | `GPIO 14` |

---
## ⚙️ Setup and Installation

### 1. Hardware Setup

1. Mount the Maker Feather AIoT S3 on a breadboard.
2. Connect all sensors according to the pin configuration table.
3. Ensure all components share a common ground (GND).
4. Power the system via USB or a regulated 5V supply.

### 2. Software Setup (Microcontroller)
1. Install **Arduino IDE**.
2. Add ESP32 board support using the following URL:
   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
3. Select the board:
   ```text
   ESP32S3 Dev Module
   ```
4. Install the required libraries:
   * `Firebase ESP Client` (Mobizt)
   * `DHT Sensor Library`
   * `TinyGPS++`
5. Configure your WiFi and Firebase credentials in the source code.
6. Upload the firmware to the **Maker Feather AIoT S3**.

### 3. Firebase Configuration
1. Create a Firebase project.
2. Enable **Realtime Database**.
3. Set database rules to allow read/write access *(for development)*.
4. Copy the **API key** and **database URL** into:
   * Microcontroller firmware
   * Web dashboard configuration

### 4. Web Dashboard Setup
1. Open the `index.html` file.
2. Update the Firebase configuration details.
3. *(Optional)* Configure **EmailJS** for emergency email alerts.
4. Open `index.html` in a browser to access the live dashboard.

---

## 📦 Dependencies and Requirements

| Category | Requirements |
| :--- | :--- |
| **Hardware** | • Maker Feather AIoT S3<br>• Environmental and motion sensors<br>• GPS module<br>• Stable WiFi connection<br>• Power supply |
| **Microcontroller Software** | • Arduino IDE<br>• ESP32 Board Package<br>• Firebase ESP Client<br>• DHT Library<br>• TinyGPS++ |
| **Web Application** | • Firebase JavaScript SDK<br>• Chart.js<br>• Leaflet.js<br>• EmailJS |





