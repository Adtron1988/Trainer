// Header file for 3-button keypad driver
#ifndef KEYPAD_H
#define KEYPAD_H

#include <reg52.h>

// --- Pin Definitions ---
// Assumes buttons are connected to these pins and have external pull-ups.
// The firmware will enable internal pull-ups if available, but external is safer.
sbit KEY_UP     = P1^0;
sbit KEY_DOWN   = P1^1;
sbit KEY_ENTER  = P1^2;

// --- Key Definitions ---
// An enum to represent the keys for easier handling.
typedef enum {
    NO_KEY,
    KEY_UP_PRESSED,
    KEY_DOWN_PRESSED,
    KEY_ENTER_PRESSED
} key_t;

// --- Function Prototypes ---

/**
 * @brief Scans the keypad and returns the currently pressed key.
 * This function includes a software debounce delay.
 * @return A value from the key_t enum representing the pressed key, or NO_KEY.
 */
key_t keypad_get_key(void);

#endif // KEYPAD_H
