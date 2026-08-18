# Smart Home System

## Project Information

**Project Name:** Smart Home System\
**Developer:** Maiadah Hamood\
**Platform:** Wokwi\
**Microcontroller:** ESP32\
**IoT Platform:** Blynk\
**Notification System:** Telegram Bot

## Project Description

This project is a Smart Home System designed and simulated using the
Wokwi platform and an ESP32 microcontroller.

The system combines several sensors and output components to demonstrate
smart-home monitoring and control. The project also uses the **Blynk**
platform for IoT monitoring and control, and a **Telegram Bot** to
receive notifications and alerts from the system.

## Components Used

-   ESP32
-   PIR Motion Sensor
-   HC-SR04 Ultrasonic Sensor
-   DHT22 Temperature and Humidity Sensor
-   Relay Module
-   LED
-   Buzzer
-   Resistors
-   Breadboard and jumper wires

## IoT Platforms and Communication

### Blynk

The **Blynk** platform was used to connect the ESP32 project to an IoT
dashboard. It allows monitoring and controlling the smart home system
remotely through the Blynk application.

### Telegram Bot

A **Telegram Bot** was integrated into the project to send notifications
and alerts. When specific events or conditions occur in the smart home
system, the user can receive notifications through Telegram.

## Project Features

-   Motion detection using the PIR sensor.
-   Distance detection using the ultrasonic sensor.
-   Temperature and humidity monitoring using the DHT22 sensor.
-   Output indication using an LED.
-   Audible indication using a buzzer.
-   Device control using a relay module.
-   Remote monitoring and control using Blynk.
-   Sending alerts and notifications through a Telegram Bot.
-   ESP32 used as the main controller.

## Project Files

-   `diagram.json` --- Contains the Wokwi circuit diagram and component
    connections.
-   `sketch.ino` --- Contains the ESP32 Arduino code.
-   `libraries.txt` --- Contains the libraries required by the project.
-   `wokwi-project` --- Wokwi project configuration file.

## How to Run the Project

1.  Open the project on Wokwi.
2.  Load the project files.
3.  Start the simulation.
4.  Test the sensors and observe the connected output components.
5.  Connect the project to the Blynk platform according to the
    configuration in the code.
6.  Configure the Telegram Bot to receive system notifications.
7.  Test the sensors and verify that the required alerts are received
    through Telegram.

## Circuit Diagram

The project is simulated using an ESP32 connected to multiple sensors
and output devices.

## Author

**Maiadah Hamood**

This project was created as an IoT project using the Wokwi simulation
platform, Blynk IoT platform, and Telegram Bot notification system.
