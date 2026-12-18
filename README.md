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
- Rechargeable lithium battery power supply
- GPIO expansion board integration

## Hardware Components

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32 Development Board | 1 | Main controller and wireless communication |
| ESP32 GPIO Expansion Board | 1 | GPIO accessibility and organised wiring |
| Johnson Geared DC Motors | 4 | Vehicle movement |
| BTS7960 Motor Drivers | 2 | Motor direction and power control |
| 11.1V 3S Lithium Battery Pack | 1 | Power supply |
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

```mermaid
flowchart TD
    A[Android Mobile Application] -->|Wi-Fi| B[ESP32 Development Board]
    B --> C[GPIO Expansion Board]

    C -->|Motor Control| D[BTS7960 Motor Driver 1]
    C -->|Motor Control| E[BTS7960 Motor Driver 2]

    D --> F[Johnson Motors - Left Side]
    E --> G[Johnson Motors - Right Side]

    F --> H[Robotic Vehicle Movement]
    G --> H

    I[11.1V Rechargeable Lithium Battery] --> J[Power Distribution]
    J -.-> B
    J -.-> D
    J -.-> E
```

*Motor grouping is assumed; exact GPIO assignments and power distribution are not verified.*

## Working Principle

1. The mobile application communicates with the ESP32 through Wi-Fi.
2. The ESP32 receives directional control commands from the application.
3. The microcontroller generates control signals for the BTS7960 motor drivers.
4. The motor drivers control the operation and direction of the DC motors.
5. The four motors enable forward, backward, left and right movement of the vehicle.
6. An 11.1V rechargeable lithium battery pack powers the vehicle's electrical system.
   
## Firmware and Control Interface

The repository includes a reconstructed ESP32 firmware developed using Embedded C/C++ and Arduino IDE.

### Firmware Features

- ESP32 Wi-Fi access point
- Browser-based mobile control interface
- Directional movement and stop controls
- PWM-based motor speed control
- Dual BTS7960 motor driver interfacing
- Communication timeout
- Simulation mode

### Software Requirements

- Arduino IDE
- ESP32 Arduino Board Package (3.x)
- WiFi and WebServer libraries

### Source Code

[View ESP32 Firmware](esp32_robot_control.ino)

**Note:** The firmware is a reconstruction of the original project functionality. GPIO assignments are illustrative, and the original Android application has been replaced with a browser-based control interface. Physical motor outputs are disabled by default, and hardware testing is pending.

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

### Completed Robotic Vehicle

<img src="robot-prototype.jpg" width="400" alt="Completed robotic vehicle">

*Complete ESP32-based robotic vehicle with integrated electronic components.*

### ESP32 and Motor Driver Integration

<img src="esp32-hardware-integration.jpg" width="400" alt="ESP32 hardware integration">

*ESP32 development board, GPIO expansion board and BTS7960 motor driver integration.*

### Motor and Chassis Assembly

<img src="motor-and-chassis-assembly.jpg" width="400" alt="Motor and chassis assembly">

*Four Johnson geared DC motors mounted on a custom-fabricated wooden chassis.*

*All photographs are original frames extracted from the project video.*

## Hardware Walkthrough


https://github.com/user-attachments/assets/1c4d116b-8e04-45d0-a4de-33cfa6bfff9a


A detailed view of the vehicle's electronic components, wiring, motor mounting and mechanical assembly.


## Developer

**Shlok Shukla**

B.Tech - Electronics and Communication Engineering

[LinkedIn](https://www.linkedin.com/in/shlokshukla1305) |
[GitHub](https://github.com/shlok1305-afk)
