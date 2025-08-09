/*
  Temperature Controller

  This program reads the temperature from a K-type thermocouple using a MAX6675
  amplifier and controls a heating element via a relay to maintain a set temperature.

  Hardware:
  - Arduino Uno
  - MAX6675 Thermocouple Amplifier
  - K-Type Thermocouple
  - 5V Relay Module
  - Heating Element

  Wiring:
  - See schematic.txt for details.
*/

// Include the MAX6675 library.
// You will need to install this library in your Arduino IDE.
// Go to Sketch > Include Library > Manage Libraries... and search for "MAX6675" by Adafruit.
#include "max6675.h"

// Define the pins for the MAX6675 sensor.
const int thermo_so_pin = 12; // Serial Out
const int thermo_cs_pin = 10; // Chip Select
const int thermo_sck_pin = 13; // Serial Clock

// Define the pin for the relay.
const int relay_pin = 7;

// Create an instance of the MAX6675 library.
MAX6675 thermocouple(thermo_sck_pin, thermo_cs_pin, thermo_so_pin);

// --- Configuration ---
// Set the desired temperature in Celsius.
double setpoint_temperature = 150.0;

// Hysteresis is used to prevent the relay from rapidly switching on and off
// when the temperature is very close to the setpoint.
double hysteresis = 2.0;
// The heater will turn ON when the temperature drops below (setpoint - hysteresis)
// and turn OFF when it rises above the setpoint.

void setup() {
  // Initialize serial communication for monitoring.
  Serial.begin(9600);
  while (!Serial) {
    ; // wait for serial port to connect. Needed for native USB port only
  }

  // Set the relay pin as an output.
  pinMode(relay_pin, OUTPUT);

  // Initialize the relay to the OFF state.
  // The relay module might be active-low or active-high.
  // We assume active-high here (HIGH turns it ON, LOW turns it OFF).
  // If your relay works the opposite way, swap HIGH and LOW.
  digitalWrite(relay_pin, LOW); // Start with the heater OFF

  Serial.println("Temperature Controller Initialized");
  Serial.print("Setpoint: ");
  Serial.print(setpoint_temperature);
  Serial.println(" C");

  // Wait for the MAX6675 to stabilize.
  delay(500);
}

void loop() {
  // Read the temperature from the thermocouple.
  double current_temperature = thermocouple.readCelsius();

  // Check if the reading is valid.
  if (isnan(current_temperature)) {
    Serial.println("Error: Could not read temperature from thermocouple.");
  } else {
    // Print the current temperature.
    Serial.print("Current Temp: ");
    Serial.print(current_temperature);
    Serial.print(" C, ");

    // --- Control Logic ---
    if (current_temperature < (setpoint_temperature - hysteresis)) {
      // Temperature is below the target range, turn the heater ON.
      digitalWrite(relay_pin, HIGH);
      Serial.println("Heater: ON");
    } else if (current_temperature >= setpoint_temperature) {
      // Temperature is at or above the setpoint, turn the heater OFF.
      digitalWrite(relay_pin, LOW);
      Serial.println("Heater: OFF");
    } else {
      // Temperature is within the hysteresis band, maintain the current state.
      // We just print the current state without changing it.
      Serial.print("Heater: ");
      if(digitalRead(relay_pin) == HIGH) {
        Serial.println("ON");
      } else {
        Serial.println("OFF");
      }
    }
  }

  // Wait for a second before the next reading.
  delay(1000);
}
