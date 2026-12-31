# ESP32 WiFi MQTT Offline Data Buffering

## Project Overview
This project demonstrates a network-connected IoT device using an ESP32, DHT22 temperature and humidity sensor, and MQTT communication.

The device collects sensor readings and publishes them to an MQTT broker over WiFi. It also handles network interruptions using automatic reconnection and offline data buffering.

## Components Used
- ESP32 Development Board
- DHT22 Temperature and Humidity Sensor
- Pushbutton
- Wokwi Simulator
- MQTT Broker (broker.emqx.io)
- MQTTX Web Client

## Software and Libraries
- Arduino C++
- WiFi.h
- PubSubClient
- DHT Sensor Library

## Working Principle
1. The ESP32 connects to the WiFi network.
2. The DHT22 sensor reads temperature and humidity values every 3 seconds.
3. The readings are formatted as JSON data.
4. The data is published to the MQTT broker.
5. When WiFi is disconnected, sensor readings are stored in an offline buffer.
6. The ESP32 automatically attempts to reconnect to WiFi and MQTT.
7. Once the connection is restored, buffered readings are published to the MQTT broker.
8. New sensor readings continue to be published normally.

## MQTT Configuration
- **MQTT Broker:** broker.emqx.io
- **Port:** 1883
- **Topic:** upstartinterns/task03/kanimozhi
- **Protocol:** MQTT

## Offline Buffering and Reconnection
A buffer with a capacity of 20 readings is implemented to temporarily store sensor data during network interruptions.

The ESP32 checks the network connection periodically and attempts to reconnect. Once MQTT connectivity is restored, the stored readings are published.

A pushbutton is used to simulate a WiFi disconnection and test the offline buffering and reconnection process.

## Testing and Results
The project was tested using the Wokwi ESP32 simulator and MQTTX Web Client.

The following operations were verified:
- Successful WiFi connection.
- Successful MQTT connection.
- Temperature and humidity data publishing.
- Offline data buffering during WiFi disconnection.
- Automatic WiFi and MQTT reconnection.
- Successful publishing of buffered readings after reconnection.
- Receiving MQTT messages through MQTTX.

## Project Files
- `sketch.ino` – ESP32 source code.
- `diagram.json` – Circuit connection configuration.
- `libraries.txt` – Required Wokwi libraries.
- `MQTT_Data_Received.png` – MQTT data reception evidence.
- `Offline_Buffering.png` – Offline data buffering evidence.
- `Reconnection_Test.png` – WiFi and MQTT reconnection evidence.

## Simulation
Developed and tested using the Wokwi ESP32 simulator.

**Wokwi Project Link:** https://wokwi.com/projects/484919066172668929

## Conclusion
This project successfully demonstrates an IoT device that publishes sensor readings using MQTT and handles unreliable network connectivity through automatic reconnection and offline data buffering.
