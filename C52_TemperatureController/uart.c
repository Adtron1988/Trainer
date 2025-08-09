#include "uart.h"
#include <reg52.h>

// Note: The baud_rate parameter is not used to calculate the reload value.
// Instead, we use a pre-calculated value for common baud rates with an
// 11.0592 MHz crystal to ensure accuracy.
void uart_init(unsigned long baud_rate) {
    // Configure Timer 1 for baud rate generation
    TMOD &= 0x0F; // Clear Timer 1 mode bits
    TMOD |= 0x20; // Set Timer 1 to Mode 2 (8-bit auto-reload)

    // Set baud rate. For 11.0592 MHz crystal:
    // 9600 baud -> TH1 = 0xFD
    // 4800 baud -> TH1 = 0xFA
    // 2400 baud -> TH1 = 0xF4
    // 1200 baud -> TH1 = 0xE8
    // We will use 9600 as the standard.
    if (baud_rate == 9600) {
        TH1 = 0xFD;
    } else {
        TH1 = 0xFD; // Default to 9600
    }

    // Configure Serial Control (SCON) register
    // Mode 1: 8-bit UART, variable baud rate
    SCON = 0x50;

    // Start Timer 1
    TR1 = 1;
}

void uart_tx(char c) {
    SBUF = c; // Load character into the buffer
    while (TI == 0); // Wait for the transmission to complete
    TI = 0; // Clear the transmit interrupt flag
}

void uart_print(char *str) {
    while (*str) {
        uart_tx(*str++);
    }
}
