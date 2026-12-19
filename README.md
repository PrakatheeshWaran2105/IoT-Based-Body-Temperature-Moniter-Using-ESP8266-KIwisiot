# Smart Body Temperature Monitoring Using ESP8266 and KiwisIoT

## Overview

This project implements an IoT-Based Smart Body Temperature Monitoring System using NodeMCU ESP8266 and the DS18B20 digital temperature sensor.

The system measures temperature and transmits the collected data to the KiwisIoT cloud platform using Wi-Fi connectivity. Users can monitor temperature readings remotely through an online dashboard.

## Features

- Real-time temperature measurement.
- ESP8266 Wi-Fi connectivity.
- Cloud-based temperature monitoring.
- Live dashboard visualization.
- Remote monitoring through KiwisIoT.

## Hardware Requirements

| Component | Quantity |
|---|---|
| NodeMCU ESP8266 | 1 |
| DS18B20 Temperature Sensor | 1 |
| 4.7KΩ Resistor | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- OneWire Library
- DallasTemperature Library
- KiwisIoT Library

## Circuit Connections

| DS18B20 | NodeMCU ESP8266 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| DATA | D2 (GPIO4) |

**Note:** Connect a 4.7KΩ pull-up resistor between DATA and 3.3V.

## Working Principle

1. DS18B20 measures the temperature.
2. NodeMCU ESP8266 receives the sensor readings.
3. ESP8266 connects to Wi-Fi.
4. Temperature data is transmitted to KiwisIoT.
5. The cloud dashboard displays the temperature readings.

## Installation

1. Install Arduino IDE.
2. Install ESP8266 board support.
3. Install the required libraries.
4. Download or clone this repository.
5. Open the Arduino source code.
6. Configure Wi-Fi credentials.
7. Configure your KiwisIoT dashboard ID.
8. Select NodeMCU ESP8266 and upload the code.

## Applications

- IoT educational projects.
- Remote temperature monitoring prototypes.
- Smart healthcare demonstrations.
- Cloud-based temperature monitoring.

## Project Output

Temperature readings are collected by the DS18B20 sensor and displayed on the KiwisIoT cloud dashboard.

**Healthcare disclaimer:** This educational prototype is not a certified medical device and should not be used for diagnosis or treatment.

## Project Link:https://www.hackster.io/prakatheesh2105/iot-based-body-temperature-moniter-using-esp8266-kiwisiot-e08b40

- KiwisIoT Platform: https://kiwisiot.in/
- KiwisIoT Projects: https://github.com/Kiwistron/KiwisIoT-Projects
