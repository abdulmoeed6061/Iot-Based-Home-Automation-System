# Iot-Based-Home-Automation-System
IoT-Based Home Automation System

Project Overview

This project is developed as part of the Computer Networks Lab. It is an IoT-based home automation system using an ESP32-S3 microcontroller.

The system monitors environmental conditions and motion inside a home using different sensors. Sensor data is transmitted wirelessly over Wi-Fi using MQTT communication to a Mosquitto broker running on a computer.

Node-RED is used to process the incoming MQTT messages and display information through a web-based dashboard. The system also provides LED control through the dashboard and a physical manual switch.

Hardware Components

- ESP32-S3
- DHT11 Temperature and Humidity Sensor
- PIR Motion Sensor
- LDR
- Rain Sensor
- LED
- Manual ON/OFF Switch

Software and Technologies

- Arduino IDE
- MQTT Protocol
- Mosquitto MQTT Broker
- Mosquitto Explorer
- Node-RED
- Wi-Fi

Main Features

- Real-time temperature and humidity monitoring.
- Motion detection.
- Light intensity monitoring.
- Rain detection.
- LED control through Node-RED.
- Manual LED control using a physical switch.
- Wireless communication using MQTT.

System Architecture

ESP32-S3 → Wi-Fi → MQTT Broker (Mosquitto) → Node-RED Dashboard

Project Structure

- ESP32_Code: Microcontroller source code.
- Node-RED: Exported flows and dashboard.
- Circuit_Diagrams: Hardware wiring diagrams.
- Documentation: Setup and installation instructions.
- Screenshots: Project testing results.

Academic Information

Course: Computer Networks Lab

Project: IoT-Based Home Automation System

Degree Program: Applied Computing

Department: Institute of Data Science

University: University of Engineering and Technology, Lahore, Pakistan
