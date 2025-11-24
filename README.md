# QT AutomaticGate – Gate Automation System Using Qt6 and Arduino

**University of Passo Fundo (UPF)**  
**Course:** Programming Laboratory III  
**Professor:** Marcos José Brusso  
**Student:** Otávio Flamia  

---

## Overview

QT AutomaticGate is a control application developed with **Qt6 (C++)**, **CMake**, and **Arduino**, designed to automate the opening and closing of a gate based on distance sensing.

An Arduino equipped with an **HC-SR04 ultrasonic sensor** and a **servo motor** performs the physical actions, while the desktop program provides a user-friendly interface for monitoring and manual control.

The software focuses on a clean and objective user experience, offering visual feedback, log tracking, and automated serial detection.

---

## Feature Set

- Automatic identification of the Arduino’s serial port  
- Gate operation through the graphical interface (open/close)  
- Continuous distance monitoring  
- Manual override mode  
- State logging:
  - Real-time display of logs  
  - Export logs to file  
- Informational **About** window  
- Interface built with Qt6 Widgets  

---

## System Structure

### Arduino — Hardware Logic

The Arduino module is responsible for:

- Distance measurement with the HC-SR04 sensor  
- Servo motor actuation to open or close the mechanism  
- LED indicators:
  - Green → gate open  
  - Red → gate closed  
- Processing and reacting to the following commands:
  - `ACTIVATE`
  - `OPEN_MANUAL`

Data is transmitted in a structured text format over the USB serial connection.

---

### Qt6 Application — Software Logic

Main modules include:

- **MainWindow** — provides the operational interface  
- **SerialComm** — handles device communication and connection management  
- **LogManager** — responsible for storing and retrieving logs  
- **AboutDialog** — shows project and author information  
- **Control logic** — manages behavior according to received sensor data  

The application was developed using Qt6 Widgets and SerialPort components.

---

## Requirements

### Software Needed

- Qt6 (Widgets + SerialPort)  
- CMake 3.16 or later  
- GCC/G++ toolchain  
- Qt Creator (optional but recommended)
- **Operating System: Ubuntu Linux (recommended environment used during development)**

---

## Author

Otávio Flamia  
Computer Engineering – UPF  
GitHub: https://github.com/otaflamia  

---

## License

Distributed under the MIT License, permitting free use, modification, and redistribution for academic or commercial purposes.
