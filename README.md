# Temperature Controller using Arduino and Thermocouple

This project implements a simple temperature controller using an Arduino Uno, a MAX6675 thermocouple amplifier, and a relay module. The system is designed to maintain a specified temperature by switching a heating element on and off.

## Features

- **Temperature Monitoring:** Reads temperature from a K-type thermocouple.
- **ON/OFF Control:** Simple bang-bang control logic with hysteresis to maintain a setpoint temperature.
- **Serial Output:** Provides real-time temperature and heater status via the Arduino's serial monitor.
- **Configurable:** Easily change the setpoint temperature and hysteresis in the code.

## Hardware Requirements

- **Microcontroller:** Arduino Uno (or any other compatible board)
- **Thermocouple Sensor:** K-Type Thermocouple
- **Thermocouple Amplifier:** MAX6675 Breakout Board
- **Switching Device:** 5V Single Channel Relay Module
- **Heating Element:** Any heating element that can be controlled by the relay (e.g., a 12V heating cartridge, a mains-powered heater).
- **Power Supplies:**
  - A power supply for the Arduino (e.g., USB or a 9V adapter).
  - A separate power supply suitable for your heating element.

## Setup and Installation

### 1. Wiring the Circuit

Connect the components as described in the `schematic.txt` file. Double-check all connections before applying power.

**Safety Warning:** Be extremely careful if you are working with mains voltage (110V/230V). Incorrect wiring can be dangerous. If you are not experienced with mains voltage, please consult an electrician or use a low-voltage heating element.

### 2. Setting up the Arduino IDE

1.  **Install Arduino IDE:** If you haven't already, download and install the Arduino IDE from the [official Arduino website](https://www.arduino.cc/en/software).

2.  **Install the MAX6675 Library:** The `TemperatureController.ino` sketch requires the Adafruit MAX6675 library. To install it:
    - Open the Arduino IDE.
    - Go to `Sketch` -> `Include Library` -> `Manage Libraries...`.
    - In the Library Manager, search for "MAX6675".
    - Find the "MAX6675 library by Adafruit" and click `Install`.

### 3. Uploading the Code

1.  **Open the Sketch:** Open the `TemperatureController/TemperatureController.ino` file in the Arduino IDE.
2.  **Configure the Setpoint (Optional):** If you want to change the target temperature, modify the `setpoint_temperature` variable at the top of the file. You can also adjust the `hysteresis` value.
3.  **Connect the Arduino:** Connect your Arduino Uno to your computer via USB.
4.  **Select Board and Port:** In the IDE, go to `Tools` -> `Board` and select "Arduino Uno". Then, go to `Tools` -> `Port` and select the correct serial port for your Arduino.
5.  **Upload:** Click the "Upload" button (the right-arrow icon) to compile and upload the sketch to the Arduino.

## How to Use

1.  **Power Up:** Ensure both the Arduino and the heating element's power supply are turned on.
2.  **Monitor:** Open the Serial Monitor in the Arduino IDE (`Tools` -> `Serial Monitor` or Ctrl+Shift+M). Set the baud rate to `9600`.
3.  **Observe:** The serial monitor will display the current temperature and the status of the heater (ON/OFF). The system will now automatically regulate the temperature to your setpoint.

## How it Works

The MAX6675 module reads the temperature from the thermocouple and sends it to the Arduino via SPI communication. The Arduino code compares the `current_temperature` to the `setpoint_temperature`.

- If `current_temperature` is less than `setpoint_temperature - hysteresis`, the Arduino sends a HIGH signal to the relay, turning the heater **ON**.
- If `current_temperature` is greater than or equal to `setpoint_temperature`, the Arduino sends a LOW signal to the relay, turning the heater **OFF**.

The hysteresis value prevents the relay from "chattering" or switching rapidly when the temperature is hovering around the setpoint.
