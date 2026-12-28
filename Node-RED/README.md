Node-RED Dashboard and MQTT Integration

Overview

Node-RED is used in this project to create a web-based dashboard for monitoring and controlling the IoT-Based Home Automation System.

It receives sensor data from the ESP32-S3 through the MQTT protocol using the Mosquitto MQTT broker. The received data is processed and displayed on the dashboard in an easy-to-understand format.

Main Functions

The Node-RED dashboard provides the following features:

1. Temperature Monitoring: Displays temperature readings received from the DHT11 sensor.
2. Humidity Monitoring: Displays the humidity level inside the home.
3. Motion Detection: Shows the motion detection status received from the PIR sensor.
4. Light Monitoring: Displays light intensity information from the LDR sensor.
5. Rain Detection: Displays the readings received from the rain sensor.
6. LED Control: Provides an interface to control the LED connected to the ESP32-S3.
7. Real-Time Monitoring: Updates the dashboard as new MQTT messages arrive.

MQTT Communication

Node-RED communicates with the ESP32-S3 through the Mosquitto MQTT broker.

The ESP32-S3 publishes sensor readings to MQTT topics, while Node-RED subscribes to the relevant topics and displays the received information.

Communication Flow

ESP32-S3 → Wi-Fi → Mosquitto MQTT Broker → Node-RED → Dashboard

For LED control, Node-RED sends a control message through MQTT, which is received by the ESP32-S3.

Software Requirements

- Node.js
- Node-RED
- Node-RED Dashboard package used in the project
- Mosquitto MQTT Broker
- MQTT connection to the ESP32-S3

Installation and Setup

1. Install Node.js on your computer.
2. Install Node-RED.
3. Start Node-RED.
4. Open the Node-RED editor in your browser.
5. Import the exported "flows.json" file.
6. Configure the MQTT broker connection using your Mosquitto broker address and port.
7. Deploy the flow.
8. Open the dashboard to view sensor readings and control the LED.

Project Files

- "flows.json" – Exported Node-RED flow containing the MQTT configuration, data processing nodes, and dashboard components.
- "dashboard_screenshot.png" – Screenshot of the completed Node-RED dashboard.

Notes

The Mosquitto MQTT broker must be running, and the ESP32-S3 and computer must be connected to the same reachable network for local MQTT communication.

Project

Title: IoT-Based Home Automation System

Course: Computer Networks Lab

Department: Institute of Data Science

University: University of Engineering and Technology, Lahore, Pakistan
