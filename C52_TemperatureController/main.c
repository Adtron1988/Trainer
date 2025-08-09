#include <stdio.h> // For sprintf
#include "lcd.h"
#include "keypad.h"
#include "uart.h"
#include "adc.h"
#include "rtd.h"

// --- Pin Definitions ---
sbit RELAY_PIN = P1^5;

// --- Global Variables ---
int current_temperature = 0;
int setpoint_temperature = 100; // Default setpoint: 100 C
int hysteresis = 5;             // Default hysteresis: 5 C

// A simple UI state machine
typedef enum {
    STATE_DISPLAY_TEMP,
    STATE_EDIT_SETPOINT,
    STATE_EDIT_HYSTERESIS
} ui_state_t;

ui_state_t ui_state = STATE_DISPLAY_TEMP;

// --- Helper Function Prototypes ---
void update_display(void);
void handle_keypad_input(void);
void apply_control_logic(void);

// External delay function from lcd.c (or a shared delay module)
extern void delay_ms(unsigned int count);

// --- Main Application ---
void main(void) {
    // Initialization
    lcd_init();
    uart_init(9600);
    adc_init();
    RELAY_PIN = 0; // Start with heater OFF

    lcd_print("System Starting");
    delay_ms(2000);

    while (1) {
        // 1. Read Temperature
        unsigned int adc_val = adc_read();
        current_temperature = rtd_get_temperature(adc_val);

        // 2. Handle User Input
        handle_keypad_input();

        // 3. Apply Control Logic
        apply_control_logic();

        // 4. Update Display
        update_display();

        // 5. Send data to PC (optional)
        // char buffer[32];
        // sprintf(buffer, "Temp:%d,Set:%d\r\n", current_temperature, setpoint_temperature);
        // uart_print(buffer);

        // 6. Loop Delay
        delay_ms(500);
    }
}

void apply_control_logic(void) {
    if (current_temperature < (setpoint_temperature - hysteresis)) {
        RELAY_PIN = 1; // Turn heater ON
    } else if (current_temperature >= setpoint_temperature) {
        RELAY_PIN = 0; // Turn heater OFF
    }
    // If inside the hysteresis band, do nothing (maintain state).
}

void handle_keypad_input(void) {
    key_t key = keypad_get_key();

    if (key == NO_KEY) {
        return; // No input, nothing to do
    }

    switch (ui_state) {
        case STATE_DISPLAY_TEMP:
            if (key == KEY_ENTER_PRESSED) {
                // Cycle through states: Display -> Edit Setpoint -> Edit Hysteresis -> Display
                ui_state = STATE_EDIT_SETPOINT;
            }
            break;

        case STATE_EDIT_SETPOINT:
            if (key == KEY_UP_PRESSED) {
                setpoint_temperature++;
            } else if (key == KEY_DOWN_PRESSED) {
                setpoint_temperature--;
            } else if (key == KEY_ENTER_PRESSED) {
                ui_state = STATE_EDIT_HYSTERESIS;
            }
            break;

        case STATE_EDIT_HYSTERESIS:
            if (key == KEY_UP_PRESSED) {
                hysteresis++;
            } else if (key == KEY_DOWN_PRESSED) {
                hysteresis--;
                if (hysteresis < 1) hysteresis = 1; // Hysteresis must be at least 1
            } else if (key == KEY_ENTER_PRESSED) {
                ui_state = STATE_DISPLAY_TEMP; // Done editing, return to main display
            }
            break;
    }
}

void update_display(void) {
    char line1[17];
    char line2[17];

    lcd_clear();

    switch (ui_state) {
        case STATE_DISPLAY_TEMP:
            sprintf(line1, "Temp: %dC", current_temperature);
            sprintf(line2, "Set: %dC  %s", setpoint_temperature, RELAY_PIN ? "ON" : "OFF");
            break;

        case STATE_EDIT_SETPOINT:
            sprintf(line1, "Set Setpoint:");
            sprintf(line2, "> %dC", setpoint_temperature);
            break;

        case STATE_EDIT_HYSTERESIS:
            sprintf(line1, "Set Hysteresis:");
            sprintf(line2, "> %dC", hysteresis);
            break;
    }

    lcd_set_cursor(0, 0);
    lcd_print(line1);
    lcd_set_cursor(1, 0);
    lcd_print(line2);
}
