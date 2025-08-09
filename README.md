# Temperature Control Project

This repository contains a complete temperature control system based on the 89C52 microcontroller, along with a PC-based graphical user interface (GUI) for monitoring.

## Project Structure

This project is divided into two main components, located in their respective directories:

1.  [**C52_TemperatureController/**](./C52_TemperatureController/)
    -   This directory contains the firmware for the 89C52 microcontroller.
    -   It is written in C and designed to be compiled with the SDCC toolchain.
    -   **Features:**
        -   Reads temperature from an RTD sensor (via an external ADC).
        -   Displays data on a 16x2 character LCD.
        -   Allows user input via a 3-button keypad to adjust the setpoint and hysteresis.
        -   Controls a heating element via a relay.
        -   Sends data to a PC via a serial (UART) connection.
    -   Please see the `C52_TemperatureController/README.md` for detailed information on hardware assumptions, pinouts, and compilation instructions.

2.  [**PC_GUI/**](./PC_GUI/)
    -   This directory contains a Python-based GUI to monitor the temperature controller.
    -   **Features:**
        -   Connects to the microcontroller over a serial port.
        -   Displays the current temperature and setpoint in real-time.
        -   Automatically detects available COM ports.
    -   Please see the `PC_GUI/README.md` for setup and usage instructions.

## Overview

This project replaces the initial Arduino-based proof-of-concept with a full implementation based on the user's original request for an 89C52-based system. All necessary drivers, application logic, and documentation have been created from scratch.
