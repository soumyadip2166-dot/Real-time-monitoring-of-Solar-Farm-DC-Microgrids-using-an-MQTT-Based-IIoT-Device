# Real-Time Monitoring of DC Microgrids in Solar Farms Using MQTT-Based IIoT and Node-RED

This repository contains the implementation of a real-time monitoring system for DC microgrids in solar farms using MQTT-based Industrial Internet of Things (IIoT) devices integrated with Node-RED. The system is designed to provide continuous monitoring, visualization, and analysis of key electrical parameters in renewable energy installations.

## Overview

The proposed system utilizes voltage and current sensors connected to solar panels to measure electrical parameters in real time. An ESP32 microcontroller acquires sensor data and calculates the corresponding power output. The collected data is transmitted wirelessly to a Raspberry Pi server through a Wi-Fi network using the MQTT protocol, ensuring lightweight, reliable, and efficient communication.

Node-RED serves as the central platform for data processing, management, and visualization. Through an interactive dashboard, users can monitor real-time voltage, current, and power values, enabling effective supervision of solar farm operations.

## Key Features

* Real-time monitoring of DC microgrid parameters
* ESP32-based data acquisition and processing
* MQTT protocol for reliable IoT communication
* Raspberry Pi server integration
* Interactive Node-RED dashboard for visualization
* Wireless data transmission via Wi-Fi
* Scalable and cost-effective architecture
* Suitable for solar farms and renewable energy applications
* Easy deployment and customization

## System Architecture

1. Voltage and current sensors collect electrical measurements from solar panels.
2. ESP32 reads sensor data and computes power output.
3. Data is published to an MQTT broker over a Wi-Fi network.
4. Raspberry Pi receives and manages incoming data.
5. Node-RED processes, stores, and visualizes the information through a web-based dashboard.

## Applications

* Solar farm monitoring
* DC microgrid supervision
* Renewable energy management systems
* Smart energy monitoring
* Industrial IoT (IIoT) applications
* Research and educational projects

## Technologies Used

* ESP32
* Raspberry Pi
* MQTT Protocol
* Node-RED
* Wi-Fi Communication
* Voltage and Current Sensors
* IoT and IIoT Frameworks

## Objective

The primary objective of this project is to provide a reliable, scalable, and low-cost monitoring solution for renewable energy systems, enabling efficient data collection, real-time visualization, and improved operational decision-making in solar-powered DC microgrids.


## Related Publication

If you use this work, please cite our conference paper:

**Soumyadip Banerjee, Priyanka Kumari, and Tanmoy Maity**,  
*"Real-Time Monitoring of DC Microgrids of Solar Farms Using an MQTT-Based IIoT Device with Node-RED Integration,"*  
2025 IEEE 1st International Conference on Smart and Sustainable Developments in Electrical Engineering (SSDEE), 2025.

DOI: https://doi.org/10.1109/SSDEE64538.2025.10967828
