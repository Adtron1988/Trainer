#include "keypad.h"

// A simple busy-wait delay function for debouncing.
// It's duplicated from lcd.c for simplicity. In a larger project,
// this should be in its own shared delay module.
void keypad_delay_ms(unsigned int count) {
    unsigned int i, j;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 1275; j++); // Calibrated for ~1ms delay
    }
}

// Debounce time in milliseconds
#define DEBOUNCE_DELAY 20

key_t keypad_get_key(void) {
    // 8051 ports are often set to 1 for input mode (relying on pull-ups)
    P1 |= 0x07; // Set P1.0, P1.1, P1.2 to input

    if (KEY_UP == 0) {
        keypad_delay_ms(DEBOUNCE_DELAY); // Wait for debounce
        if (KEY_UP == 0) {
            while(KEY_UP == 0); // Wait for key release
            return KEY_UP_PRESSED;
        }
    }

    if (KEY_DOWN == 0) {
        keypad_delay_ms(DEBOUNCE_DELAY);
        if (KEY_DOWN == 0) {
            while(KEY_DOWN == 0); // Wait for key release
            return KEY_DOWN_PRESSED;
        }
    }

    if (KEY_ENTER == 0) {
        keypad_delay_ms(DEBOUNCE_DELAY);
        if (KEY_ENTER == 0) {
            while(KEY_ENTER == 0); // Wait for key release
            return KEY_ENTER_PRESSED;
        }
    }

    return NO_KEY; // No key was pressed
}
