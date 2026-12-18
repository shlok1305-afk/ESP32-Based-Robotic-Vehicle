# ESP32-Based Robotic Vehicle

## Project Overview

A custom-built Wi-Fi-controlled robotic vehicle developed using an ESP32 microcontroller, four Johnson geared DC motors, and BTS7960 motor drivers.

The vehicle features a self-fabricated wooden chassis and an Android-based wireless control interface. The project focuses on embedded systems, wireless communication, motor control, and hardware-software integration.

## Project Objectives

- Develop a functional wireless-controlled robotic vehicle.
- Implement Wi-Fi communication using ESP32.
- Integrate high-current motor drivers with DC motors.
- Design and fabricate a custom robotic chassis.
- Gain practical experience in embedded systems and IoT.

## Key Features

- Wi-Fi-based operation
- Android mobile application control
- Forward, backward, left and right movement
- Four-motor drive system
- Custom wooden chassis
- Rechargeable LiPo battery power supply
- GPIO expansion board integration

## Hardware Components

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32 Development Board | 1 | Main controller and wireless communication |
| ESP32 GPIO Expansion Board | 1 | GPIO accessibility and organised wiring |
| Johnson Geared DC Motors | 4 | Vehicle movement |
| BTS7960 Motor Drivers | 2 | Motor direction and power control |
| 11.1V 3S LiPo Battery Pack | 1 | Power supply |
| Wheels | 4 | Vehicle mobility |
| Wooden Chassis | 1 | Mechanical structure |
| Connecting Wires | As required | Electrical connections |

## Software and Technologies

- Arduino IDE
- Embedded C/C++
- ESP32 GPIO
- Wi-Fi Communication
- Android Mobile Application
- DC Motor Control
- Hardware-Software Integration

## System Architecture

    Android Mobile Application
               |
          Wi-Fi Communication
               |
        ESP32 Development Board
               |
        GPIO Expansion Board
               |
        BTS7960 Motor Drivers
               |
       Four Johnson DC Motors
               |
          Vehicle Movement

## Working Principle

1. The mobile application communicates with the ESP32 through Wi-Fi.
2. The ESP32 receives directional control commands from the application.
3. The microcontroller generates control signals for the BTS7960 motor drivers.
4. The motor drivers control the operation and direction of the DC motors.
5. The four motors enable forward, backward, left and right movement of the vehicle.
6. An 11.1V LiPo battery pack powers the vehicle's electrical system.

## My Contributions

- Mechanical design and fabrication of the wooden chassis.
- Selection and integration of hardware components.
- ESP32 programming and wireless communication.
- Motor driver interfacing and electrical connections.
- Battery integration and power management.
- Vehicle assembly, testing and troubleshooting.

## Skills Demonstrated

- Embedded Systems
- Internet of Things (IoT)
- ESP32 Programming
- Wireless Communication
- Microcontroller Interfacing
- DC Motor Control
- Robotics
- Hardware Prototyping
- System Integration
- Technical Troubleshooting

## Applications

- Wireless-controlled robotic platforms
- Industrial mobile robot prototypes
- Educational robotics
- IoT-based vehicle control
- Embedded systems development

## Future Improvements

- Ultrasonic obstacle detection
- Autonomous navigation
- Real-time battery monitoring
- Camera integration
- Speed feedback using motor encoders
- Custom mobile or web-based control interface

## Project Gallery

Project photographs and demonstration videos will be added.

## Developer

**Shlok Shukla**

B.Tech - Electronics and Communication Engineering

[LinkedIn](https://www.linkedin.com/in/shlokshukla1305) |
[GitHub](https://github.com/shlok1305-afk)
