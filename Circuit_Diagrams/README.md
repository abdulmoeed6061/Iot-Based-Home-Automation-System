Circuit Diagrams – IoT-Based Home Automation System

Overview

This folder contains the circuit diagrams and hardware connection details of our IoT-Based Home Automation System. The project uses an ESP32-S3 microcontroller to connect different sensors and control an LED.

The circuit is designed to monitor environmental conditions and motion while providing LED control through the ESP32-S3 and a physical manual switch.

Hardware Components

The following components are used in the project:

- ESP32-S3 Development Board
- DHT11 Temperature and Humidity Sensor
- PIR Motion Sensor
- LDR (Light Dependent Resistor)
- Rain Sensor
- LED
- Manual ON/OFF Switch
- Resistors
- Jumper Wires
- Breadboard

GPIO Pin Configuration

Hardware Component| ESP32-S3 GPIO Pin
DHT11 Data| GPIO 4
PIR Sensor OUT| GPIO 5
LDR Analog Output| GPIO 6
Rain Sensor AO| GPIO 7
LED Control| GPIO 16
Manual Switch| GPIO 17

Circuit Diagrams

1. Complete Circuit Diagram

Shows the overall connection of the ESP32-S3 with all sensors, LED and manual switch.

2. Sensor Connections

Illustrates the connections of the DHT11, PIR, LDR and rain sensor with the ESP32-S3.

3. LED and Manual Switch Circuit

Shows the LED control circuit and the physical switch connected to the ESP32-S3.

4. LDR Voltage Divider

Illustrates the connection of the standalone LDR with a fixed resistor for analog light intensity measurement.

Hardware Connection Guidelines

- All components must have appropriate power and ground connections.
- The LDR requires a voltage divider circuit for analog measurement.
- The LED should be connected through a suitable current-limiting resistor.
- Sensor signal voltages must remain within the ESP32-S3 GPIO voltage limits.
- The circuit connections should match the GPIO configuration used in the Arduino source code.

Project Information

Project Title: IoT-Based Home Automation System

Course: Computer Networks Lab

Degree Program: Applied Computing

Department: Institute of Data Science

University: University of Engineering and Technology, Lahore, Pakistan
