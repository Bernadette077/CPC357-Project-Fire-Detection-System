# Smart IoT Fire Detection System

This project integrates multi-sensor fire detection with real-time cloud alerting and geolocation tracking. It evaluates environmental hazards and provides localized auditory/visual alerts while publishing emergency telemetry to a cloud-based dashboard. The system is powered by the Maker Feather AIoT S3 and utilizes MQTT protocol for remote monitoring.

## Feature

### Fire and Environmental Monitoring

The system utilizes multiple sensors such as the 5-Channel Flame sensor, MQ-7 gas sensor, and DHT11 Temperature & Humidity sensor to continuously monitor the surroundings. The logic evaluates the severity of the fire in the environment based on all the sensor’s combined data to prevent false alarms:
