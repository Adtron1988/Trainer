// Header file for ADC driver (assumed MCP3201 via bit-banged SPI)
#ifndef ADC_H
#define ADC_H

#include <reg52.h>

// --- Pin Definitions ---
// Based on assumptions in README.md
sbit ADC_CS   = P3^2; // Chip Select
sbit ADC_MISO = P3^3; // Master In, Slave Out (Data from ADC)
sbit ADC_SCLK = P3^4; // Serial Clock

// --- Function Prototypes ---

/**
 * @brief Initializes the pins for the ADC communication.
 */
void adc_init(void);

/**
 * @brief Reads a 12-bit value from the MCP3201 ADC.
 * @return The 12-bit digital value from the ADC (0-4095).
 */
unsigned int adc_read(void);

#endif // ADC_H
