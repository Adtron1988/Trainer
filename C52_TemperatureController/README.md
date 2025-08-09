# 89C52 Temperature Controller

This project is a firmware for a temperature control system based on the Intel 89C52 microcontroller. It is designed to read temperature from an RTD sensor, display it on a character LCD, and allow a user to set a target temperature (setpoint) and hysteresis using push buttons. The system controls a heating element via a relay and can communicate with a PC over a serial (RS232) interface.

## Features

-   **Temperature Monitoring:** Reads temperature from an RTD sensor via an ADC.
-   **User Interface:**
    -   16x2 Character LCD for displaying current temperature, setpoint, and heater status.
    -   Three push buttons (UP, DOWN, ENTER) for adjusting setpoint and hysteresis.
-   **ON/OFF Control:** Bang-bang control with configurable hysteresis.
-   **PC Communication:** Sends temperature data to a PC via UART for monitoring.

## Assumed Hardware

Since a specific schematic was not provided, this firmware is based on the following assumed hardware connections. **You may need to modify the pin definitions in the source code if your hardware differs.**

### Microcontroller
-   **MCU:** 89C52 or compatible 8051-core microcontroller.
-   **Crystal Frequency:** 11.0592 MHz (This is a common choice for 8051 projects as it allows for standard baud rates to be generated easily).

### Peripherals and Connections

-   **LCD (16x2 Character):** Connected in 4-bit mode.
    -   `P2.0` -> LCD RS
    -   `P2.1` -> LCD R/W (can be tied to GND if only writing)
    -   `P2.2` -> LCD E
    -   `P2.4` -> LCD D4
    -   `P2.5` -> LCD D5
    -   `P2.6` -> LCD D6
    -   `P2.7` -> LCD D7

-   **Push Buttons:** Three buttons with pull-up resistors (firmware expects active-low).
    -   `P1.0` -> UP Button
    -   `P1.1` -> DOWN Button
    -   `P1.2` -> ENTER Button

-   **ADC (for RTD Sensor):**
    -   **Assumed ADC:** MCP3201 (12-bit SPI ADC). A different ADC will require changes to the `adc.c` driver.
    -   The RTD (e.g., a PT100) is assumed to be part of a voltage divider or Wheatstone bridge circuit that provides a voltage proportional to temperature to the ADC input.
    -   `P3.2` -> ADC CS (Chip Select)
    -   `P3.3` -> ADC MISO (Master In, Slave Out)
    -   `P3.4` -> ADC SCLK (Serial Clock)

-   **Relay (for Heater Control):**
    -   `P1.5` -> Relay Input (active-high)

-   **Serial Communication (RS232):**
    -   The firmware uses the 89C52's built-in UART.
    -   `P3.0` (RXD) -> To TX pin of RS232 level converter (e.g., MAX232)
    -   `P3.1` (TXD) -> To RX pin of RS232 level converter (e.g., MAX232)

## Compilation

This project is intended to be compiled using the **SDCC (Small Device C Compiler)**. A `Makefile` is provided. To compile the code, navigate to this directory in your terminal and run:

```bash
make
```

This will generate a `main.hex` file, which can be flashed onto the 89C52 microcontroller using a suitable programmer.
