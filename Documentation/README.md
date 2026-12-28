Project Documentation – IoT-Based Home Automation System

1. Introduction

The IoT-Based Home Automation System is developed as part of the Computer Networks Lab project. It uses an ESP32-S3 microcontroller to monitor environmental conditions and motion inside a home.

The system collects information through different sensors and transmits it wirelessly using Wi-Fi and the MQTT communication protocol. Mosquitto is used as the MQTT broker, while Node-RED provides a web-based dashboard for monitoring sensor information and controlling an LED.

2. Hardware Requirements

The following hardware components are used:

Component| Purpose
ESP32-S3| Main microcontroller
DHT11| Temperature and humidity monitoring
PIR Sensor| Motion detection
LDR| Light intensity detection
Rain Sensor| Rain detection
LED| Lighting control
Manual Switch| Physical LED control
Resistors and Jumper Wires| Circuit connections

3. Hardware Pin Configuration

The following GPIO pins are used for connecting the components to the ESP32-S3.

Component| ESP32-S3 GPIO
DHT11| GPIO 4
PIR Sensor| GPIO 5
LDR| GPIO 6
Rain Sensor (Analog)| GPIO 7
LED| GPIO 16
Manual Switch| GPIO 17

4. Software Requirements

The project requires the following software:

- Arduino IDE – Programming the ESP32-S3.
- ESP32 Board Package – ESP32 development support.
- Mosquitto MQTT Broker – Receiving MQTT messages.
- Mosquitto Explorer – Monitoring MQTT topics and messages.
- Node.js – Runtime required for Node-RED.
- Node-RED – Processing sensor data and creating the dashboard.

5. System Configuration

5.1 ESP32-S3 Configuration

1. Install Arduino IDE.
2. Install the ESP32 board package.
3. Select the appropriate ESP32-S3 board.
4. Install the required sensor and MQTT libraries.
5. Configure the Wi-Fi credentials.
6. Enter the Mosquitto broker IP address and port.
7. Upload the project code to the ESP32-S3.

5.2 MQTT Broker Configuration

1. Install Mosquitto on a Windows computer.
2. Configure the MQTT broker.
3. Start the Mosquitto service.
4. Identify the computer's local network IP address.
5. Configure the ESP32-S3 to connect to the broker.
6. Use Mosquitto Explorer to verify incoming MQTT messages.

The default MQTT port is 1883 when using an unencrypted local MQTT connection.

5.3 Node-RED Configuration

1. Install Node.js and Node-RED.
2. Start Node-RED.
3. Open the Node-RED editor.
4. Import the project's exported flow file.
5. Configure the MQTT broker connection.
6. Deploy the flow.
7. Open the dashboard to monitor sensor information and control the LED.

6. Working Principle

The system works through the following process:

1. Sensors collect environmental and motion-related information.
2. ESP32-S3 reads the sensor values.
3. ESP32-S3 connects to the Wi-Fi network.
4. Sensor information is published to the Mosquitto MQTT broker.
5. Node-RED receives the MQTT messages.
6. The received information is processed and displayed on the dashboard.
7. The user can control the LED through the dashboard.
8. A physical switch also provides manual LED control.

7. Network Communication

MQTT (Message Queuing Telemetry Transport) is used as the communication protocol.

It follows a publish/subscribe architecture:

- ESP32-S3 acts as an MQTT publisher for sensor information.
- Mosquitto acts as the MQTT broker.
- Node-RED subscribes to the required sensor topics.
- Node-RED can publish LED control commands that are received by the ESP32-S3.

Wi-Fi provides the network connectivity between the devices.

8. Testing and Results

The following tests are performed:

- Temperature and humidity sensor testing.
- PIR motion detection testing.
- LDR light detection testing.
- Rain sensor testing.
- MQTT communication testing.
- Node-RED dashboard testing.
- LED control testing.
- Manual switch testing.

The sensors and MQTT communication were tested with the ESP32-S3. The Node-RED dashboard is used to monitor the received information and provide LED control.

9. Limitations

- The system depends on Wi-Fi connectivity.
- MQTT communication requires an operational broker.
- The monitoring and control functions depend on the ESP32-S3 remaining powered.
- The current implementation controls an LED rather than a complete range of household appliances.
- Sensor readings may be affected by environmental conditions and sensor accuracy.

10. Conclusion

The project demonstrates the use of IoT technologies and computer networking concepts in home automation. ESP32-S3, Wi-Fi, MQTT, Mosquitto, and Node-RED work together to provide sensor monitoring and LED control through a web-based interface.

The project demonstrates practical implementation of wireless communication, MQTT publish/subscribe architecture, and IoT-based automation.

---

Course: Computer Networks Lab

Project Title: IoT-Based Home Automation System

Degree Program: Applied Computing

Department: Institute of Data Science

University: University of Engineering and Technology, Lahore, Pakistan
