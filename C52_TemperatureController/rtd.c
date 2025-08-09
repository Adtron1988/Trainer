#include "rtd.h"

// --- Calibration Constants ---
// These values are placeholders and MUST be calibrated with the actual
// hardware for accurate readings. They define the linear approximation range.
#define ADC_VAL_MIN  500  // Raw ADC value at TEMP_MIN
#define TEMP_MIN     20   // Temperature in Celsius at ADC_VAL_MIN

#define ADC_VAL_MAX  3500 // Raw ADC value at TEMP_MAX
#define TEMP_MAX     300  // Temperature in Celsius at ADC_VAL_MAX

int rtd_get_temperature(unsigned int adc_value) {
    long temp; // Use 'long' to prevent overflow in intermediate calculations

    // Handle cases where the reading is outside our calibrated range
    if (adc_value < ADC_VAL_MIN) {
        return TEMP_MIN;
    }
    if (adc_value > ADC_VAL_MAX) {
        return TEMP_MAX;
    }

    // --- Linear Interpolation ---
    // Formula: Temp = Temp_Min + ( (ADC - ADC_Min) * (Temp_Max - Temp_Min) ) / (ADC_Max - ADC_Min)
    // We use integer arithmetic to keep it efficient for the 8051.

    temp = (long)(adc_value - ADC_VAL_MIN);
    temp *= (long)(TEMP_MAX - TEMP_MIN);
    temp /= (long)(ADC_VAL_MAX - ADC_VAL_MIN);
    temp += TEMP_MIN;

    return (int)temp;
}
