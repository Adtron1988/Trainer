# PC GUI for Temperature Controller

This is a simple graphical user interface (GUI) for monitoring the 89C52 Temperature Controller. It is written in Python and uses the Tkinter and PySerial libraries.

## Features

-   Connects to the microcontroller via a serial port.
-   Displays the current temperature and setpoint in real-time.
-   Automatically detects available serial ports.

## Requirements

-   Python 3.x
-   PySerial library

## How to Run

1.  **Enable Serial Output in Firmware:**
    Before running the GUI, you must enable the serial output feature in the microcontroller's firmware. To do this, uncomment the following lines in `C52_TemperatureController/main.c`:
    ```c
    // char buffer[32];
    // sprintf(buffer, "Temp:%d,Set:%d\r\n", current_temperature, setpoint_temperature);
    // uart_print(buffer);
    ```
    Then, recompile and re-flash the firmware to the 89C52.

2.  **Install Dependencies:**
    Navigate to this directory (`PC_GUI`) in your terminal and install the required library using pip:
    ```bash
    pip install -r requirements.txt
    ```

3.  **Run the GUI:**
    Execute the `gui.py` script:
    ```bash
    python gui.py
    ```

4.  **Connect to the Device:**
    -   Select the correct serial port for your device from the dropdown menu.
    -   Click the "Connect" button.
    -   The GUI should now display the temperature data being sent from the microcontroller.
