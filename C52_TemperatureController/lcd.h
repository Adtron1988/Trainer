// Header file for 16x2 Character LCD driver (4-bit mode)
#ifndef LCD_H
#define LCD_H

#include <reg52.h> // For sbit and sfr type definitions

// --- Pin Definitions ---
// Connections based on the assumptions in README.md
// Data port
#define LCD_DATA_PORT P2
// Control pins
sbit LCD_RS = P2^0;
sbit LCD_RW = P2^1; // Note: This pin can be tied to GND if only writing to LCD
sbit LCD_E  = P2^2;

// --- Function Prototypes ---

/**
 * @brief Initializes the LCD in 4-bit mode.
 * Must be called before any other LCD functions.
 */
void lcd_init(void);

/**
 * @brief Sends a command to the LCD.
 * @param cmd The command byte to send.
 */
void lcd_command(unsigned char cmd);

/**
 * @brief Sends a data byte (character) to the LCD.
 * @param data_char The character to display.
 */
void lcd_data(unsigned char data_char);

/**
 * @brief Clears the LCD display and returns the cursor to the home position.
 */
void lcd_clear(void);

/**
 * @brief Sets the cursor to a specific location on the LCD.
 * @param row The row number (0 or 1).
 * @param col The column number (0 to 15).
 */
void lcd_set_cursor(unsigned char row, unsigned char col);

/**
 * @brief Prints a null-terminated string on the LCD at the current cursor position.
 * @param str Pointer to the string to be printed.
 */
void lcd_print(char *str);

#endif // LCD_H
