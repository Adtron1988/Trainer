#include "lcd.h"

// --- Private Helper Functions ---

// A simple busy-wait delay function.
// Note: The duration is approximate and depends on the MCU clock speed.
// For a 11.0592 MHz crystal, this is roughly in milliseconds.
void delay_ms(unsigned int count) {
    unsigned int i, j;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 1275; j++); // Calibrated for ~1ms delay
    }
}

// Sends a pulse to the Enable (E) pin.
void lcd_enable_pulse(void) {
    LCD_E = 1;
    delay_ms(1); // A small delay is required
    LCD_E = 0;
}

// Sends a 4-bit nibble to the LCD.
void lcd_send_nibble(unsigned char nibble) {
    // Clear the upper 4 bits of the port
    LCD_DATA_PORT &= 0x0F;
    // Write the nibble to the upper 4 bits of the port
    LCD_DATA_PORT |= (nibble & 0xF0);
    lcd_enable_pulse();
}

// --- Public Functions ---

void lcd_command(unsigned char cmd) {
    LCD_RS = 0; // Select command register
    LCD_RW = 0; // Select write operation
    lcd_send_nibble(cmd);        // Send upper nibble
    lcd_send_nibble(cmd << 4);   // Send lower nibble
}

void lcd_data(unsigned char data_char) {
    LCD_RS = 1; // Select data register
    LCD_RW = 0; // Select write operation
    lcd_send_nibble(data_char);      // Send upper nibble
    lcd_send_nibble(data_char << 4); // Send lower nibble
}

void lcd_init(void) {
    // Initial delay for LCD power-up
    delay_ms(20);

    // --- 4-bit Initialization Sequence ---
    // See Hitachi HD44780 datasheet for details.
    LCD_RS = 0;
    LCD_RW = 0;

    // Step 1: Send 0x30
    lcd_send_nibble(0x30);
    delay_ms(5);

    // Step 2: Send 0x30 again
    lcd_send_nibble(0x30);
    delay_ms(1);

    // Step 3: Send 0x30 again
    lcd_send_nibble(0x30);
    delay_ms(1);

    // Step 4: Set to 4-bit mode by sending 0x20
    lcd_send_nibble(0x20);
    delay_ms(1);

    // --- Configure LCD ---
    // Now we can send full 8-bit commands

    // Function Set: 4-bit mode, 2-line display, 5x8 font
    lcd_command(0x28);
    delay_ms(1);

    // Display ON/OFF Control: Display on, cursor off, blink off
    lcd_command(0x0C);
    delay_ms(1);

    // Entry Mode Set: Increment cursor, no display shift
    lcd_command(0x06);
    delay_ms(1);

    // Clear Display
    lcd_clear();
}

void lcd_clear(void) {
    lcd_command(0x01);
    delay_ms(2); // The clear command takes longer
}

void lcd_set_cursor(unsigned char row, unsigned char col) {
    unsigned char address;
    if (row == 0) {
        address = 0x80 + col;
    } else {
        address = 0xC0 + col;
    }
    lcd_command(address);
}

void lcd_print(char *str) {
    while (*str) {
        lcd_data(*str++);
    }
}
