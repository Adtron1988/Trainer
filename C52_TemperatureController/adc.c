#include "adc.h"

void adc_init(void) {
    // Set pin directions
    ADC_CS = 1;   // Deselect ADC initially
    ADC_SCLK = 0; // Clock is initially low
    ADC_MISO = 1; // MISO is an input
}

unsigned int adc_read(void) {
    unsigned int adc_value = 0;
    unsigned char i;

    // 1. Select the ADC
    ADC_SCLK = 0;
    ADC_CS = 0;

    // 2. The MCP3201 datasheet indicates we need to wait for t_SU:CS
    //    and then the first two clock cycles are for null bits.
    //    We will read 14 bits in total to get the 12 data bits.
    //    The first bit read is a null bit, the second is a null bit,
    //    and then the 12 data bits follow.

    // Clock out the first two null bits
    ADC_SCLK = 1;
    ADC_SCLK = 0;
    ADC_SCLK = 1;
    ADC_SCLK = 0;

    // 3. Read the 12 data bits
    for (i = 0; i < 12; i++) {
        ADC_SCLK = 1;
        adc_value <<= 1; // Shift left to make space for the next bit
        if (ADC_MISO) {
            adc_value |= 0x01; // Set the LSB if MISO is high
        }
        ADC_SCLK = 0;
    }

    // 4. Deselect the ADC
    ADC_CS = 1;

    return adc_value;
}
