// Header file for UART serial communication driver
#ifndef UART_H
#define UART_H

/**
 * @brief Initializes the UART for serial communication.
 * Configures Timer 1 to generate the baud rate.
 * Assumes an 11.0592 MHz crystal for standard baud rates.
 * @param baud_rate The desired baud rate (e.g., 9600).
 */
void uart_init(unsigned long baud_rate);

/**
 * @brief Transmits a single character via UART.
 * @param c The character to send.
 */
void uart_tx(char c);

/**
 * @brief Transmits a null-terminated string via UART.
 * @param str Pointer to the string to send.
 */
void uart_print(char *str);

#endif // UART_H
