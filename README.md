# Project CPC357 - Smart Residential Fire Detection System (FireAlert)

## Group Members
1. Bernadette Lee Pei Chen (163517)
2. Nur Asma Mardhiah binti Roszi (162175)

## Project Overview

This project integrates multi-sensor fire detection with real-time cloud alerting and geolocation tracking. It evaluates environmental hazards and provides localized auditory/visual alerts while publishing emergency telemetry to a cloud-based dashboard. The system is powered by the Maker Feather AIoT S3 and utilizes MQTT protocol for remote monitoring.

## Feature

### 1. Fire and Environmental Monitoring

<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/9a71ca01-f01c-4f22-b14e-89ecf9c975dc" />

The system utilizes multiple sensors such as the 5-Channel Flame sensor, MQ-7 gas sensor, and DHT11 Temperature & Humidity sensor to continuously monitor the surroundings. The logic evaluates the severity of the fire in the environment based on all the sensor’s combined data to prevent false alarms:

  - Safe Status: No fire or gas leak detected. LEDs and buzzer remain inactive.

  - Warning Status: Moderate risk of fire detected. The Yellow LED pulses and the buzzer emits a low-frequency chirp.

  - Danger Status: High fire risk confirmed. The Red LED lights up and the buzzer emits a high-frequency siren.

### 2. IoT Communication and Remote Alerting

<img width="1585" height="715" alt="image" src="https://github.com/user-attachments/assets/c6e88560-a008-4c9e-b4c2-a77a971b597b" />

When a **“Danger”** state is triggered, the system automatically packages all the sensor readings, human occupancy status, and GPS coordinates into a single data packet.

  - **User Notification:** A notification is sent to the user device stating there is a “Danger” fire status with all sensor data displayed for viewing.

  - **SOS Emergency Alert:** An SOS alert is triggered to send coordinates to a web application map, allowing the Fire Station to see the exact location of the emergency.

### 3. Data Monitoring and Analysis
<img width="1812" height="959" alt="image" src="https://github.com/user-attachments/assets/c22ec8d5-2393-4a78-9d3c-8a8239386d70" />

- **Real-Time Visualization:** The system converts raw sensor data into live, scannable telemetry, allowing for immediate situational awareness of Temperature, Humidity, and Smoke levels.

- **False Alarm Mitigation:** The system utilizes a multi-sensor decision input that requires simultaneous confirmation from Temperature, Smoke Concentration, and 5-Channel Flame Sensor sensors before escalating to a "Danger" state.
