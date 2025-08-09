#include <reg52.h>
#include <stdio.h> // For sprintf

//================================================================================
// Hardware Pin Assignments (Assumed)
//================================================================================

// LCD Connections (Port 2 for data, Port 3 for control)
#define LCD_DATA P2
sbit LCD_RS = P3^5;
sbit LCD_RW = P3^6;
sbit LCD_EN = P3^7;

// ADC 0804 Connections (Port 1 for data, Port 3 for control)
#define ADC_DATA P1
sbit ADC_CS = P3^2;
sbit ADC_RD = P3^3;
sbit ADC_WR = P3^4;
sbit ADC_INTR = P0^1; // Using P0.1 for INTR

// Heater Control Pin
sbit HEATER_PIN = P0^0;

//================================================================================
// Global Variables
//================================================================================

int SETPOINT = 75; // Initial temperature setpoint, can be changed via UART

// Buffer for receiving serial commands
char rx_buffer[20];
unsigned char rx_index = 0;
bit new_command_received = 0;


//================================================================================
// Function Prototypes
//================================================================================

// UART Functions
void uart_init();
void uart_tx(char c);
void uart_string(char *s);
void process_command();

// LCD Functions
void lcd_cmd(unsigned char cmd);
void lcd_data(unsigned char dat);
void lcd_init();
void lcd_string(char *str);
void delay(unsigned int ms);

// ADC Functions
unsigned int read_adc();

// Temperature Conversion
int convert_to_celsius(unsigned int adc_value);

// Main Function
void main();

//================================================================================
// Main Program Logic
//================================================================================

void main() {
    char tx_buffer[25];
    int current_temp;
    unsigned int adc_val;

    // Initialization
    lcd_init();
    uart_init(); // Initialize UART for serial comms
    ADC_CS = 0;  // Chip Select for ADC is active low
    HEATER_PIN = 0; // Start with heater off

    EA = 1; // Enable Global Interrupts
    ES = 1; // Enable Serial Interrupt

    lcd_string("PC Link Active");
    delay(1500);
    lcd_cmd(0x01); // Clear screen

    while(1) {
        // 1. Check for and process any new commands from PC
        if (new_command_received) {
            process_command();
        }

        // 2. Read Temperature
        adc_val = read_adc();

        // 3. Convert to Celsius
        current_temp = convert_to_celsius(adc_val);

        // 4. Display Temperature and Setpoint on LCD
        sprintf(tx_buffer, "Temp:%dC Set:%dC", current_temp, SETPOINT);
        lcd_cmd(0x80); // Line 1
        lcd_string(tx_buffer);

        // 5. Control Heater and display status
        if (current_temp < SETPOINT) {
            HEATER_PIN = 1; // Turn heater ON
            lcd_cmd(0xC0); // Line 2
            lcd_string("Heater: ON ");
        } else {
            HEATER_PIN = 0; // Turn heater OFF
            lcd_cmd(0xC0);
            lcd_string("Heater: OFF");
        }

        // 6. Send data to PC via UART
        sprintf(tx_buffer, "TEMP:%d,HEATER:%d,SET:%d\n", current_temp, (int)HEATER_PIN, SETPOINT);
        uart_string(tx_buffer);

        delay(1000); // Wait 1 second before next cycle
    }
}

//================================================================================
// Function Implementations
//================================================================================

/*
 * @brief Initializes the UART for 9600 baud communication at 11.0592MHz.
 */
void uart_init() {
    TMOD = 0x20; // Timer 1, Mode 2 (8-bit auto-reload)
    TH1 = 0xFD;  // Baud rate = 9600 for 11.0592MHz crystal
    SCON = 0x50; // 8-bit data, 1 stop bit, REN enabled
    TR1 = 1;     // Start Timer 1
}

/*
 * @brief Transmits a single character via UART.
 * @param c: The character to transmit.
 */
void uart_tx(char c) {
    SBUF = c;
    while(TI == 0); // Wait for transmission to complete
    TI = 0; // Clear transmit interrupt flag
}

/*
 * @brief Transmits a null-terminated string via UART.
 * @param s: Pointer to the string.
 */
void uart_string(char *s) {
    while(*s) {
        uart_tx(*s++);
    }
}

/*
 * @brief Serial Port Interrupt Service Routine.
 *        Reads incoming characters and buffers them.
 *        A command is considered complete upon receiving a newline ('\n').
 */
void serial_ISR() interrupt 4 {
    char received_char;
    if (RI) {
        received_char = SBUF;
        RI = 0; // Clear receive interrupt flag

        if (received_char == '\n' || rx_index >= sizeof(rx_buffer) - 1) {
            rx_buffer[rx_index] = '\0'; // Null-terminate the string
            rx_index = 0;
            new_command_received = 1; // Signal main loop to process
        } else {
            rx_buffer[rx_index++] = received_char;
        }
    }
}

/*
 * @brief Parses and acts on commands received from the PC.
 *        Currently supports "SET=XXX" to change the setpoint.
 */
void process_command() {
    int new_setpoint = 0;
    // Check if the command is to set the temperature (e.g., "SET=120")
    if (rx_buffer[0] == 'S' && rx_buffer[1] == 'E' && rx_buffer[2] == 'T' && rx_buffer[3] == '=') {
        // Simple atoi implementation
        int i = 4;
        while(rx_buffer[i] != '\0') {
            if (rx_buffer[i] >= '0' && rx_buffer[i] <= '9') {
                new_setpoint = new_setpoint * 10 + (rx_buffer[i] - '0');
            }
            i++;
        }
        SETPOINT = new_setpoint;
    }
    new_command_received = 0; // Clear the flag
}

/*
 * @brief Provides a delay in milliseconds.
 * @param ms: The delay time in milliseconds.
 */
void delay(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++) {
        for(j = 0; j < 1275; j++); // Calibrated for 11.0592 MHz crystal
    }
}

/*
 * @brief Sends a command to the LCD.
 * @param cmd: The command to be sent.
 */
void lcd_cmd(unsigned char cmd) {
    LCD_DATA = cmd;
    LCD_RS = 0; // Command Register
    LCD_RW = 0; // Write operation
    LCD_EN = 1;
    delay(1);
    LCD_EN = 0;
}

/*
 * @brief Sends data to the LCD.
 * @param dat: The data character to be sent.
 */
void lcd_data(unsigned char dat) {
    LCD_DATA = dat;
    LCD_RS = 1; // Data Register
    LCD_RW = 0; // Write operation
    LCD_EN = 1;
    delay(1);
    LCD_EN = 0;
}

/*
 * @brief Initializes the 16x2 LCD in 8-bit mode.
 */
void lcd_init() {
    delay(20);
    lcd_cmd(0x38); // 8-bit mode, 2 lines, 5x7 font
    delay(5);
    lcd_cmd(0x0C); // Display ON, Cursor OFF
    delay(5);
    lcd_cmd(0x01); // Clear display
    delay(5);
    lcd_cmd(0x80); // Force cursor to beginning of 1st line
}

/*
 * @brief Displays a string on the LCD.
 * @param str: Pointer to the string to be displayed.
 */
void lcd_string(char *str) {
    while(*str) {
        lcd_data(*str++);
    }
}

/*
 * @brief Reads a value from the ADC0804.
 * @return The 8-bit digital value from the ADC.
 */
unsigned int read_adc() {
    unsigned int adc_value;
    ADC_RD = 1; // Set RD high
    ADC_WR = 0; // Set WR low to start conversion
    delay(1);
    ADC_WR = 1; // Set WR high to end the start pulse

    while(ADC_INTR == 1); // Wait for conversion to complete (INTR goes low)

    ADC_RD = 0; // Set RD low to read data
    delay(1);
    adc_value = ADC_DATA; // Read the data from the port
    ADC_RD = 1; // Set RD high to latch the data

    return adc_value;
}

/*
 * @brief Converts the ADC value to a temperature in Celsius.
 * @param adc_value: The 8-bit digital value from the ADC.
 * @return The temperature in degrees Celsius.
 * @note This is a simplified linear approximation. For an RTD like PT100,
 *       the resistance at 0°C is 100 ohms and increases by about 0.385 ohms/°C.
 *       Assuming Vref = 5V for the ADC, the resolution is 5V/255 = 19.6mV per step.
 *       We'll assume a simple mapping for this example where each ADC step
 *       corresponds to approximately 1°C. A real application would require
 *       a more accurate calibration curve or formula.
 */
int convert_to_celsius(unsigned int adc_value) {
    // Simple linear conversion: assumes the circuit is designed such that
    // the ADC range 0-255 maps roughly to a temperature range (e.g., 0-150°C).
    // Let's assume a mapping where Temp = ADC_Value * (150.0 / 255.0)
    return (int)(adc_value * 0.588);
}
